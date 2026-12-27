/**
 * @file Port_Ip.h
 * @brief Low-level IP Driver Interface for STM32F407VG Port Driver
 * @note AUTOSAR R25-11 / STM32F407VGT6
 */

#ifndef PORT_IP_H
#define PORT_IP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Port_Ip_Types.h"

/**
 * @brief Initializes the STM32F407VG Port pins according to configuration.
 * @param[in] ConfigPtr Pointer to IP configuration structure.
 */
void Port_Ip_Init(const Port_Ip_ConfigType* ConfigPtr);

/**
 * @brief Sets the pin direction at runtime.
 * @param[in] Pin Pin ID.
 * @param[in] Direction Pin direction.
 */
void Port_Ip_SetPinDirection(Port_Ip_PinType Pin, Port_Ip_PinDirectionType Direction);

/**
 * @brief Refreshes port direction.
 * @param[in] ConfigPtr Pointer to IP configuration structure.
 */
void Port_Ip_RefreshPortDirection(const Port_Ip_ConfigType* ConfigPtr);

/**
 * @brief Sets the pin mode at runtime.
 * @param[in] Pin Pin ID.
 * @param[in] Mode Pin mode.
 */
void Port_Ip_SetPinMode(Port_Ip_PinType Pin, Port_Ip_PinModeType Mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_IP_H */
/* EOF Port_Ip.h */
