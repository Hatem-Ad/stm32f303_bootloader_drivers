#ifndef APPCHECK_H
#define APPCHECK_H

#include <stdint.h>
#include "Types.h"

// Application area and SRAM limits
#define C_APP_START_ADDRESS       0x08004000UL    // First byte of the application area
#define C_APP_END_ADDRESS         0x0803FFFFUL    // Last byte of the application area
#define C_BL_SRAM_START           0x20000000UL    // SRAM start
#define C_BL_SRAM_END             0x2000A000UL    // SRAM end + 1 (40 KB)
#define C_BL_STACK_ALIGN_MASK     0x7UL           // Stack must be 8-byte aligned
#define C_BL_THUMB_BIT            0x1UL           // Bit 0 of a code address (Thumb)

/**
 * @brief  Check the first two words of an application image.
 *
 * This function reads no register and no memory, so it also runs on a PC.
 *
 * @param  stack  Initial stack pointer (first word of the image)
 * @param  reset  Reset handler address (second word of the image)
 * @return TRUE if both values are plausible, FALSE otherwise
 */
Boolean_t AppCheck_VectorsAreValid(uint32_t stack, uint32_t reset);

#endif
