#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "EXTI_interface.h"
#include "EXTI_private.h"
#include "EXTI_register.h"
#include "EXTI_config.h"

// Global Pointer to Function to hold INT ISR Address
static void (*EXTI_pvInt0Func)(void) = NULL;
static void (*EXTI_pvInt1Func)(void) = NULL;
static void (*EXTI_pvInt2Func)(void) = NULL;

/* ================= INT0 Initialization ================= */

void EXTI_voidInt0iInit(void)
{

#if INT0_SENSE == LOW_LEVEL
    CLEAR_BIT(MCUCR, MCUCR_ISC00);
    CLEAR_BIT(MCUCR, MCUCR_ISC01);
#elif INT0_SENSE == ON_CHANGE
    SET_BIT(MCUCR, MCUCR_ISC00);
    CLEAR_BIT(MCUCR, MCUCR_ISC01);
#elif INT0_SENSE == FALLING_EDGE
    CLEAR_BIT(MCUCR, MCUCR_ISC00);
    SET_BIT(MCUCR, MCUCR_ISC01);
#elif INT0_SENSE == RISING_EDGE
    SET_BIT(MCUCR, MCUCR_ISC00);
    SET_BIT(MCUCR, MCUCR_ISC01);
#else
#error "Wrong INT0_SENSE configuration option"
#endif

// Check Peripheral interrupt initial state
#if INT0_INITIAL_STATE == ENABLED
    SET_BIT(GICR, GICR_INT0);
#elif INT0_INITIAL_STATE == DISABLED
    CLEAR_BIT(GICR, GICR_INT0);
#else
#error "Wrong INT0_INITIAL_STATE configuration option"
#endif
}

/* ================= INT1 Initialization ================= */

void EXTI_voidInt1iInit(void)
{

#if INT1_SENSE == LOW_LEVEL
    CLEAR_BIT(MCUCR, MCUCR_ISC00);
    CLEAR_BIT(MCUCR, MCUCR_ISC01);
#elif INT1_SENSE == ON_CHANGE
    SET_BIT(MCUCR, MCUCR_ISC00);
    CLEAR_BIT(MCUCR, MCUCR_ISC01);
#elif INT1_SENSE == FALLING_EDGE
    CLEAR_BIT(MCUCR, MCUCR_ISC00);
    SET_BIT(MCUCR, MCUCR_ISC01);
#elif INT1_SENSE == RISING_EDGE
    SET_BIT(MCUCR, MCUCR_ISC00);
    SET_BIT(MCUCR, MCUCR_ISC01);
#else
#error "Wrong INT1_SENSE configuration option"
#endif

// Check Peripheral interrupt initial state
#if INT1_INITIAL_STATE == ENABLED
    SET_BIT(GICR, GICR_INT0);
#elif INT1_INITIAL_STATE == DISABLED
    CLEAR_BIT(GICR, GICR_INT0);
#else
#error "Wrong INT1_INITIAL_STATE configuration option"
#endif
}

/* ================= INT2 Initialization ================= */

void EXTI_voidInt2Init(void)
{
#if INT2_SENSE == FALLING_EDGE
    CLEAR_BIT(MCUCSR, MCUCSR_INT2);

#elif INT2_SENSE == RISING_EDGE
    SET_BIT(MCUCSR, MCUCSR_INT2);

#else
#error "Wrong INT2_SENSE configuration option"
#endif

#if INT2_INITIAL_STATE == ENABLED
    SET_BIT(GICR, GICR_INT2);

#elif INT2_INITIAL_STATE == DISABLED
    CLEAR_BIT(GICR, GICR_INT2);

#else
#error "Wrong INT2_INITIAL_STATE configuration option"
#endif
}

u8 EXTI_u8SetSenseControl(u8 Copy_u8INT, u8 Copy_u8Sense)
{
    u8 Local_u8StateError = OK;

    switch (Copy_u8INT)
    {
    case INT0:

        switch (Copy_u8Sense)
        {
        case LOW_LEVEL:
            CLEAR_BIT(MCUCR, MCUCR_ISC00);
            CLEAR_BIT(MCUCR, MCUCR_ISC01);
            break;

        case ON_CHANGE:
            SET_BIT(MCUCR, MCUCR_ISC00);
            CLEAR_BIT(MCUCR, MCUCR_ISC01);
            break;

        case FALLING_EDGE:
            CLEAR_BIT(MCUCR, MCUCR_ISC00);
            SET_BIT(MCUCR, MCUCR_ISC01);
            break;

        case RISING_EDGE:
            SET_BIT(MCUCR, MCUCR_ISC00);
            SET_BIT(MCUCR, MCUCR_ISC01);
            break;

        default:
            Local_u8StateError = NOK;
            break;
        }
        break;

    case INT1:

        switch (Copy_u8Sense)
        {
        case LOW_LEVEL:
            CLEAR_BIT(MCUCR, MCUCR_ISC10);
            CLEAR_BIT(MCUCR, MCUCR_ISC11);
            break;

        case ON_CHANGE:
            SET_BIT(MCUCR, MCUCR_ISC10);
            CLEAR_BIT(MCUCR, MCUCR_ISC11);
            break;

        case FALLING_EDGE:
            CLEAR_BIT(MCUCR, MCUCR_ISC10);
            SET_BIT(MCUCR, MCUCR_ISC11);
            break;

        case RISING_EDGE:
            SET_BIT(MCUCR, MCUCR_ISC10);
            SET_BIT(MCUCR, MCUCR_ISC11);
            break;

        default:
            Local_u8StateError = NOK;
            break;
        }
        break;

    case INT2:

        switch (Copy_u8Sense)
        {
        case FALLING_EDGE:
            CLEAR_BIT(MCUCSR, MCUCSR_INT2);
            break;

        case RISING_EDGE:
            SET_BIT(MCUCSR, MCUCSR_INT2);
            break;

        default:
            Local_u8StateError = NOK;
            break;
        }
        break;

    default:
        Local_u8StateError = NOK;
        break;
    }

    return Local_u8StateError;
}

u8 EXTI_u8IntEnable(u8 Copy_u8Int)
{
    u8 Local_u8StateError = OK;

    switch (Copy_u8Int)
    {
    case INT0:
        SET_BIT(GICR, GICR_INT0);
        break;

    case INT1:
        SET_BIT(GICR, GICR_INT1);
        break;

    case INT2:
        SET_BIT(GICR, GICR_INT2);
        break;

    default:
        Local_u8StateError = NOK;
        break;
    }

    return Local_u8StateError;
}

u8 EXTI_u8IntDisable(u8 Copy_u8Int)
{
    u8 Local_u8StateError = OK;

    switch (Copy_u8Int)
    {
    case INT0:
        CLEAR_BIT(GICR, GICR_INT0);
        break;

    case INT1:
        CLEAR_BIT(GICR, GICR_INT1);
        break;

    case INT2:
        CLEAR_BIT(GICR, GICR_INT2);
        break;

    default:
        Local_u8StateError = NOK;
        break;
    }

    return Local_u8StateError;
}

u8 EXTI_u8Int0SetCallBack(void (*Copy_pvInt0Func)(void))
{
    u8 Local_u8StateError = OK;

    if (Copy_pvInt0Func != NULL)
    {
        EXTI_pvInt0Func = Copy_pvInt0Func;
    }
    else
    {
        Local_u8StateError = NULL_POINTER;
    }

    return Local_u8StateError;
}

u8 EXTI_u8Int1SetCallBack(void (*Copy_pvInt1Func)(void))
{
    u8 Local_u8StateError = OK;

    if (Copy_pvInt1Func != NULL)
    {
        EXTI_pvInt1Func = Copy_pvInt1Func;
    }
    else
    {
        Local_u8StateError = NULL_POINTER;
    }

    return Local_u8StateError;
}

u8 EXTI_u8Int2SetCallBack(void (*Copy_pvInt2Func)(void))
{
    u8 Local_u8StateError = OK;

    if (Copy_pvInt2Func != NULL)
    {
        EXTI_pvInt2Func = Copy_pvInt2Func;
    }
    else
    {
        Local_u8StateError = NULL_POINTER;
    }

    return Local_u8StateError;
}

void __vector_1(void) __attribute((signal));

void __vector_1(void)
{
    if (EXTI_pvInt0Func != NULL)
    {
        EXTI_pvInt0Func();
    }
}

void __vector_2(void) __attribute((signal));

void __vector_2(void)
{
    if (EXTI_pvInt1Func != NULL)
    {
        EXTI_pvInt1Func();
    }
}

void __vector_3(void) __attribute((signal));

void __vector_3(void)
{
    if (EXTI_pvInt2Func != NULL)
    {
        EXTI_pvInt2Func();
    }
}