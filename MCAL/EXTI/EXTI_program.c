#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "EXTI_interface.h"
#include "EXTI_private.h"
#include "EXTI_register.h"
#include "EXTI_config.h"

void EXTI_voidInt0iInit(void)
{

    // Set sense control for INT0
    SET_BIT(MCUCR, MCUCR_ISC01);
    CLEAR_BIT(MCUCR, MCUCR_ISC00);

    // Peripheral interrupt enable for INT0
    SET_BIT(GICR, GICR_INT0);
}

void EXTI_voidInt1iInit(void)
{

	// Set sense control for INT0
	SET_BIT(MCUCR, MCUCR_ISC01);
	CLEAR_BIT(MCUCR, MCUCR_ISC00);

	// Peripheral interrupt enable for INT0
	SET_BIT(GICR, GICR_INT1);
}

void EXTI_voidInt2iInit(void)
{
	// Set sense control for INT2 (Falling Edge)
	CLEAR_BIT(MCUCSR, MCUCSR_INT2);

	// Peripheral interrupt enable for INT2
	SET_BIT(GICR, GICR_INT2);
}