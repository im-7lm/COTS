#ifndef ADC_INTERFACE_H
#define ADC_INTERFACE_H

#include "../../LIB/STD_TYPES.h"

/* Reference Voltage Options */
#define ADC_AREF 0
#define ADC_AVCC 1
#define ADC_INTERNAL_2_56V 3

/* Adjustment Options */
#define ADC_LEFT_ADJUST 0
#define ADC_RIGHT_ADJUST 1

/* Prescaler Options */
#define ADC_PRESCALER_2 0
#define ADC_PRESCALER_4 2
#define ADC_PRESCALER_8 3
#define ADC_PRESCALER_16 4
#define ADC_PRESCALER_32 5
#define ADC_PRESCALER_64 6
#define ADC_PRESCALER_128 7

/* ADC Channels */
#define ADC_CHANNEL_0 0
#define ADC_CHANNEL_1 1
#define ADC_CHANNEL_2 2
#define ADC_CHANNEL_3 3
#define ADC_CHANNEL_4 4
#define ADC_CHANNEL_5 5
#define ADC_CHANNEL_6 6
#define ADC_CHANNEL_7 7

void ADC_voidInit(void);

u8 ADC_u8StartConversionSync(u8 Copy_u8Channel, u16 *Copy_pu16Reading);

u8 ADC_u8StartConversionASync(u8 Copy_u8Channel, u16 *Copy_pu16Reading, void (*Copy_pvNotificationFunc)(void));

#endif