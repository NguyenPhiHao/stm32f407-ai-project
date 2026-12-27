/**
 * @file Port_Ipc.h
 * @brief IPC Wrapper Header for Port Driver
 * @note AUTOSAR R25-11 / STM32F407VGT6
 */

#ifndef PORT_IPC_H
#define PORT_IPC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Port_Types.h"
#include "Port_Ip.h"

/**
 * @brief Translates HLD config to IP config and initializes low level IP.
 * @param[in] ConfigPtr Pointer to HLD configuration.
 */
void Port_Ipc_Init(const Port_ConfigType* ConfigPtr);

/**
 * @brief Translates HLD pin direction setting to IP level.
 * @param[in] Pin Pin ID.
 * @param[in] Direction Pin direction.
 */
void Port_Ipc_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);

/**
 * @brief Translates HLD refresh port direction to IP level.
 * @param[in] ConfigPtr Pointer to HLD configuration.
 */
void Port_Ipc_RefreshPortDirection(const Port_ConfigType* ConfigPtr);

/**
 * @brief Translates HLD pin mode setting to IP level.
 * @param[in] Pin Pin ID.
 * @param[in] Mode Pin mode.
 */
void Port_Ipc_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_IPC_H */
/* EOF Port_Ipc.h */
