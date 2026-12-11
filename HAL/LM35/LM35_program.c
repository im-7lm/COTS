#include "../../LIB/STD_TYPES.h"

#include "../../MCAL/ADC/ADC_interface.h"

#include "LM35_interface.h"
#include "LM35_config.h"

u8 LM35_u8GetTemperature(u16 *Copy_pu16Temperature)
{
    u8 Local_u8ErrorState = OK;
    u16 Local_u16ADCReading;

    if (Copy_pu16Temperature == NULL)
    {
        Local_u8ErrorState = NULL_POINTER;
    }
    else
    {
        // Read ADC Channel
        Local_u8ErrorState = ADC_u8StartConversionSync(
            LM35_ADC_CHANNEL,
            &Local_u16ADCReading);

        if (Local_u8ErrorState == OK)
        {
            // Convert ADC Reading to Temperature
            *Copy_pu16Temperature =
                ((u32)Local_u16ADCReading * LM35_ADC_REF_MV) / (1023UL * 10UL);
        }
    }

    return Local_u8ErrorState;
}