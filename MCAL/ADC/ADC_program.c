#include "LIB/STD_TYPES.h"
#include "LIB/BIT_MATH.h"

#include "ADC_interface.h"
#include "ADC_config.h"
#include "ADC_private.h"
#include "ADC_register.h"

void ADC_voidInit(void)
{
    // Set AVCC As refrence voltage
    SET_BIT(ADMUX, ADMUX_REFS0);
    CLEAR_BIT(ADMUX, ADMUX_REFS1);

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

u16 ADC_u16GetChannelReading(u8 Copy_u8Channel)
{
    // Clear the MUX bits in ADMUX register
    ADMUX &= 0b11100000;

    // Set the required channel
    ADMUX |= Copy_u8Channel;

    // Start Conversion
    SET_BIT(ADCSRA, ADCSRA_ADSC);

    while ((GET_BIT(ADCSRA, ADCSRA_ADIF)) == 0)
        ;

    // clear the conversion complete flag
    SET_BIT(ADCSRA, ADCSRA_ADIF);

// Return the reading value
#if ADC_ADJUSTMENT == ADC_LEFT_ADJUST
    return (ADC_DATA >> 6);

#elif ADC_ADJUSTMENT == ADC_RIGHT_ADJUST
    return ADC_DATA;
#endif
}