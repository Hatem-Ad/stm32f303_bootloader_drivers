#include "AppCheck.h"

Boolean_t AppCheck_VectorsAreValid(uint32_t stack, uint32_t reset)
{
    // 1) Stack pointer: inside the 40 KB SRAM and 8-byte aligned
    if ((stack <= C_BL_SRAM_START) ||
        (stack > C_BL_SRAM_END)    ||
        ((stack & C_BL_STACK_ALIGN_MASK) != 0U))
    {
        return FALSE;
    }

    // 2) Reset handler: inside the application flash, Thumb bit set
    if ((reset < C_APP_START_ADDRESS) ||
        (reset > C_APP_END_ADDRESS)   ||
        ((reset & C_BL_THUMB_BIT) == 0U))
    {
        return FALSE;
    }

    return TRUE;
}
