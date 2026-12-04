#include "../../LIB/STD_TYPES.h"
#include "../../LIB/BIT_MATH.h"

#include "GIE_interface.h"
#include "GIE_register.h"

void GIE_voidEnable(void)
{
    SET_BIT(SREG, SREG_I);
}

void GIE_voidDisable(void)
{
    CLEAR_BIT(SREG, SREG_I);
}