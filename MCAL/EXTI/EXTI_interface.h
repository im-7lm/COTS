#ifndef EXTI_INTERFACE_H
#define EXTI_INTERFACE_H

#define LOW_LEVEL 1
#define ON_CHANGE 2
#define FALLING_EDGE 3
#define RISING_EDGE 4

void EXTI_voidInt0iInit(void);

void EXTI_voidInt1iInit(void);

void EXTI_voidInt2Init(void);

/* Description: A function to set the required sense control of INT0 using postbuild configuration
 * Input Copy_u8INT, Copy_u8Sense, Options For Copy_u8Sense are :
 * LOW_LEVEL
 * ON_CHANGE
 * FALLING_EDGE
 * RISING_EDGE

 * Copy_u8INT Options :
 - * INT0
 - * INT1
 - * INT2
 */

u8 EXTI_u8SetSenseControl(u8 Copy_u8INT, u8 Copy_u8Sense);

u8 EXTI_u8IntEnable(u8 Copy_u8Int);
u8 EXTI_u8IntDisable(u8 Copy_u8Int);

u8 EXTI_u8Int0SetCallBack(void (*Copy_pvInt0Func)(void));
u8 EXTI_u8Int1SetCallBack(void (*Copy_pvInt1Func)(void));
u8 EXTI_u8Int2SetCallBack(void (*Copy_pvInt2Func)(void));

#endif