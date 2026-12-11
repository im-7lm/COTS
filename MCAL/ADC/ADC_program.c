#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "ADC_interface.h"
#include "ADC_config.h"
#include "ADC_private.h"
#include "ADC_register.h"

#include <avr/interrupt.h>

static u16 *ADC_pu16Reading = NULL;
static void (*ADC_pvCallbackNotificationFunc)(void) = NULL;
static volatile u8 ADC_u8BusyState = ADC_IDLE;

static u16 ADC_u16ReadResult(void)
{
    u8 Local_u8Low;
    u8 Local_u8High;
    u16 Local_u16Result;

    // Read ADCL First
    Local_u8Low = ADCL;

    // Then Read ADCH
    Local_u8High = ADCH;

    // Get Full 10-bit Result
#if ADC_ADJUSTMENT == ADC_RIGHT_ADJUST

    Local_u16Result = ((u16)Local_u8High << 8) | Local_u8Low;

#elif ADC_ADJUSTMENT == ADC_LEFT_ADJUST

    Local_u16Result = ((u16)Local_u8High << 2) | (Local_u8Low >> 6);

#else
#error "Invalid ADC Adjustment Configuration"
#endif

    return Local_u16Result;
}

void ADC_voidInit(void)
{
    // Set Reference Voltage
#if ADC_REF_VOLTAGE == ADC_AREF

    CLEAR_BIT(ADMUX, ADMUX_REFS0);
    CLEAR_BIT(ADMUX, ADMUX_REFS1);

#elif ADC_REF_VOLTAGE == ADC_AVCC

    SET_BIT(ADMUX, ADMUX_REFS0);
    CLEAR_BIT(ADMUX, ADMUX_REFS1);

#elif ADC_REF_VOLTAGE == ADC_INTERNAL_2_56V

    SET_BIT(ADMUX, ADMUX_REFS0);
    SET_BIT(ADMUX, ADMUX_REFS1);

#else
#error "Invalid ADC Reference Voltage Configuration"
#endif

    // Set ADC Adjustment
#if ADC_ADJUSTMENT == ADC_LEFT_ADJUST

    SET_BIT(ADMUX, ADMUX_ADLAR);

#elif ADC_ADJUSTMENT == ADC_RIGHT_ADJUST

    CLEAR_BIT(ADMUX, ADMUX_ADLAR);

#else
#error "Invalid ADC Adjustment Configuration"
#endif

    // Set Prescaler
    ADCSRA &= 0b11111000;
    ADCSRA |= ADC_PRESCALER;

    // Enable ADC Peripheral
    SET_BIT(ADCSRA, ADCSRA_ADEN);
}

u8 ADC_u8StartConversionSync(u8 Copy_u8Channel, u16 *Copy_pu16Reading)
{
    u32 Local_u32Counter = 0;
    u8 Local_u8StateError = OK;

    if (Copy_pu16Reading == NULL)
    {
        Local_u8StateError = NULL_POINTER;
    }
    else if (ADC_u8BusyState == ADC_IDLE)
    {
        ADC_u8BusyState = ADC_BUSY;

        // Clear the MUX bits in ADMUX register
        ADMUX &= 0b11100000;

        // Set the required channel
        ADMUX |= Copy_u8Channel;

        // Clear ADC Interrupt Flag
        SET_BIT(ADCSRA, ADCSRA_ADIF);

        // Start Conversion
        SET_BIT(ADCSRA, ADCSRA_ADSC);

        // Polling until conversion complete or timeout
        while ((GET_BIT(ADCSRA, ADCSRA_ADIF) == 0) &&
               (Local_u32Counter != ADC_u32TIMEOUT))
        {
            Local_u32Counter++;
        }

        if (Local_u32Counter == ADC_u32TIMEOUT)
        {
            Local_u8StateError = NOK;
            ADC_u8BusyState = ADC_IDLE;
        }
        else
        {
            // Clear conversion complete flag
            SET_BIT(ADCSRA, ADCSRA_ADIF);

            // Return reading through pointer
            *Copy_pu16Reading = ADC_u16ReadResult();

            ADC_u8BusyState = ADC_IDLE;
        }
    }
    else
    {
        Local_u8StateError = BUSY_FUNC;
    }

    return Local_u8StateError;
}

u8 ADC_u8StartConversionASync(u8 Copy_u8Channel, u16 *Copy_pu16Reading, void (*Copy_pvNotificationFunc)(void))
{
    u8 Local_u8StateError = OK;

    if (ADC_u8BusyState == ADC_IDLE)
    {
        if ((Copy_pu16Reading == NULL) || (Copy_pvNotificationFunc == NULL))
        {
            Local_u8StateError = NULL_POINTER;
        }
        else
        {
            // make ADC busy in order not to work until being idle
            ADC_u8BusyState = ADC_BUSY;

            // Init the reading variable globally
            ADC_pu16Reading = Copy_pu16Reading;

            // init the callback notification function globally
            ADC_pvCallbackNotificationFunc = Copy_pvNotificationFunc;

            // Clear the MUX bits in ADMUX register
            ADMUX &= 0b11100000;

            // Set the required channel
            ADMUX |= Copy_u8Channel;

            // Clear ADC Interrupt Flag
            SET_BIT(ADCSRA, ADCSRA_ADIF);

            // Enable ADC Interrupt
            SET_BIT(ADCSRA, ADCSRA_ADIE);

            // Start Conversion
            SET_BIT(ADCSRA, ADCSRA_ADSC);
        }
    }
    else
    {
        Local_u8StateError = BUSY_FUNC;
    }

    return Local_u8StateError;
}

ISR(ADC_vect)
{
    // Read ADC result
    *ADC_pu16Reading = ADC_u16ReadResult();

    // Disable ADC Interrupt
    CLEAR_BIT(ADCSRA, ADCSRA_ADIE);

    // make ADC state be IDLE
    ADC_u8BusyState = ADC_IDLE;

    ADC_pvCallbackNotificationFunc();
}
