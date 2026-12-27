/**
 * @file Port_Ip_Types.h
 * @brief Low-level IP Types for STM32F407VG Port Driver
 * @note AUTOSAR R25-11 / STM32F407VGT6
 */

#ifndef PORT_IP_TYPES_H
#define PORT_IP_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Std_Types.h"

/** @brief Port Pin Type */
typedef uint16 Port_Ip_PinType;

/** @brief Port Pin Direction Type */
typedef enum {
    PORT_IP_PIN_IN  = 0U,
    PORT_IP_PIN_OUT = 1U
} Port_Ip_PinDirectionType;

/** @brief Port Pin Mode Type */
typedef uint8 Port_Ip_PinModeType;

/** @brief Port Pin Level Type */
typedef enum {
    PORT_IP_PIN_LEVEL_LOW  = 0U,
    PORT_IP_PIN_LEVEL_HIGH = 1U
} Port_Ip_PinLevelType;

/** @brief Port Pin Pull Resistor Type */
typedef enum {
    PORT_IP_PULL_NONE = 0U,
    PORT_IP_PULL_UP   = 1U,
    PORT_IP_PULL_DOWN = 2U
} Port_Ip_PullType;

/** @brief Port Pin Output Type */
typedef enum {
    PORT_IP_OTYPE_PP = 0U,
    PORT_IP_OTYPE_OD = 1U
} Port_Ip_OutputType;

/** @brief Port Pin Speed Type */
typedef enum {
    PORT_IP_SPEED_LOW    = 0U,
    PORT_IP_SPEED_MEDIUM = 1U,
    PORT_IP_SPEED_HIGH   = 2U,
    PORT_IP_SPEED_VERY_HIGH = 3U
} Port_Ip_SpeedType;

/** @brief Low-level Pin Configuration Structure */
typedef struct {
    uint8             portIndex;   /**< GPIO Port: 0=A, 1=B, 2=C, 3=D, etc. */
    uint8             pinIndex;    /**< Pin number: 0..15 */
    Port_Ip_PinDirectionType direction; /**< Initial Direction */
    Port_Ip_PinLevelType     level;     /**< Initial Level / Output Latch [SWS_Port_00055] */
    Port_Ip_PullType         pull;      /**< Pull-up / Pull-down */
    Port_Ip_OutputType       outputType; /**< Push-pull / Open-drain */
    Port_Ip_SpeedType        speed;     /**< Output speed */
    Port_Ip_PinModeType      mode;      /**< GPIO / Alternate Function */
    boolean                  pinDirectionChangeable; /**< Direction changeable flag */
    boolean                  pinModeChangeable;      /**< Mode changeable flag */
} Port_Ip_PinConfigType;

/** @brief Low-level Container Configuration Structure */
typedef struct {
    uint32                       numPins;  /**< Number of configured pins */
    const Port_Ip_PinConfigType* pins;     /**< Pointer to pin configurations */
} Port_Ip_ConfigType;

#ifdef __cplusplus
}
#endif

#endif /* PORT_IP_TYPES_H */
/* EOF Port_Ip_Types.h */
