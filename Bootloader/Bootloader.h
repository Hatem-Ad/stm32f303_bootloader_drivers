#ifndef BOOTLOADER_H
#define BOOTLOADER_H

#include <stdint.h>
#include "STM32F3xx.h"
#include "FLASH.h"
#include "AppCheck.h"


#define C_FW_CHUNK_SIZE           256             // Byte per chunk
#define C_BL_TRIGGER_PORT         GPIOA           // Trigger port
#define C_BL_TRIGGER_PIN          0               // Trigger pin
#define C_BL_RESET_VECTOR_OFFSET  4U              // Reset handler: second word of the vector table
#define C_BL_TICK_HZ              1000U           // SysTick frequency: 1 tick = 1 ms
#define C_BL_BOOT_DELAY_MS        5000U           // Delay before the button check and after an update
#define C_BL_ERROR_BLINK_MS       500U            // LED toggle delay when no app is started
#define C_BL_LED_PORT             GPIOE           // Status LED port
#define C_BL_LED_PIN              C_GPIO_Pin_9    // Status LED pin (red)
#define C_BL_NVIC_REG_COUNT       8U              // Number of ICER/ICPR registers
#define C_BL_NVIC_ALL_IRQS        0xFFFFFFFFU     // All 32 interrupts of one register

#define APP_START_ADDRESS   (C_FLASH_APP_BASE)
#define APP_END_ADDRESS     (C_APP_END_ADDRESS)

// Bootloader jumpReceive status
typedef enum
{
    E_BL_OK = 0,
    E_BL_ERROR
} BootStatus_t;


/* Bootloader public API */

/**
 * @brief Initialize bootloader hardware (e.g., clock, peripherals).
 */
void Bootloader_Init(void);

/**
 * @brief Check for update conditions (e.g., pin state, magic value).
 * @return 1 if update mode requested, 0 otherwise.
 */
uint8_t Bootloader_CheckForUpdate(void);

/**
 * @brief  Receives a new firmware image over UART and programs it into Flash.
 *
 * This function:
 *   - Unlocks and erases the application area in Flash
 *   - Receives the firmware in chunks from UART
 *   - Programs each chunk into Flash memory
 *   - Locks the Flash again after the update
 *
 * @note  Firmware data is received in fixed-size chunks (FW_CHUNK_SIZE).
 *        Transfer ends when no more data is received (timeout or 0 bytes).
 *        Function ensures half-word alignment for Flash writes.
 *
 * @retval BL_OK     Firmware update completed successfully
 * @retval BL_ERROR  An error occurred (unlock, erase, write, or UART failure)
 */
BootStatus_t Bootloader_ReceiveFirmware(void);

/**
 * @brief Jump to main application.
 */
void Bootloader_JumpToApp(void);

/**
 * @brief Executes the main bootloader logic.
 *
 * Initializes peripherals, checks for firmware update trigger,
 * receives new firmware if needed, and jumps to the user application.
 */
void Bootloader_run(void);

#endif 
