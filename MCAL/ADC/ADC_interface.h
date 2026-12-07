#ifndef ADC_INTERFACE_H
#define ADC_INTERFACE_H
#include "../../LIB/STD_TYPES.h"

void ADC_voidInit(void);

u16 ADC_u16GetChannelReading(u8 Copy_u8Channel);

#endif