#ifndef EXTI_REGSITER_H
#define EXTI_REGSITER_H

/* GICR*/

#define GICR *((volatile u8 *)0x5B)

#define GICR_INT0 6
#define GICR_INT1 7
#define GICR_INT2 5

/* GIFR*/

#define GIFR *((volatile u8 *)0x5A)

/* MCUCR*/

#define MCUCR *((volatile u8 *)0x55)

#define MCUCR_ISC11 3
#define MCUCR_ISC10 2
#define MCUCR_ISC01 1
#define MCUCR_ISC00 0

/* MCUCSR*/

#define MCUCSR *((volatile u8 *)0x54)

#define MCUCSR_INT2 6

#endif
