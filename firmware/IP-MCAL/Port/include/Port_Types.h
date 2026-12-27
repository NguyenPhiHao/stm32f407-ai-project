/**
 * @file Port_Types.h
 * @brief AUTOSAR R25-11 Port Driver Types
 * @note Module ID 124
 */

#ifndef PORT_TYPES_H
#define PORT_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Std_Types.h"
#include "Port_Cfg.h"

/** @brief Numeric ID of a port pin */
typedef uint16 Port_PinType;

/** @brief Possible directions of a port pin */
typedef enum {
    PORT_PIN_IN  = 0U,
    PORT_PIN_OUT = 1U
} Port_PinDirectionType;

/** @brief Possible modes of a port pin */
typedef uint8 Port_PinModeType;

/** @brief Possible pin levels */
typedef enum {
    PORT_PIN_LEVEL_LOW  = 0U,
    PORT_PIN_LEVEL_HIGH = 1U
} Port_PinLevelType;

/** @brief Pull resistor type */
typedef enum {
    PORT_PULL_NONE = 0U,
    PORT_PULL_UP   = 1U,
    PORT_PULL_DOWN = 2U
} Port_PullType;

/** @brief Output type */
typedef enum {
    PORT_OTYPE_PP = 0U,
    PORT_OTYPE_OD = 1U
} Port_OutputType;

/** @brief Speed type */
typedef enum {
    PORT_SPEED_LOW    = 0U,
    PORT_SPEED_MEDIUM = 1U,
    PORT_SPEED_HIGH   = 2U,
    PORT_SPEED_VERY_HIGH = 3U
} Port_SpeedType;

/** @brief Configuration structure for a single port pin */
typedef struct {
    Port_PinType          PinId;                  /**< Symbolic pin ID */
    Port_PinDirectionType Direction;              /**< Initial direction */
    Port_PinLevelType     Level;                  /**< Initial level [SWS_Port_00055] */
    Port_PullType         Pull;                   /**< Pull resistor */
    Port_OutputType       OutputType;             /**< Output type */
    Port_SpeedType        Speed;                  /**< Speed */
    Port_PinModeType      Mode;                   /**< Pin mode */
    boolean               PinDirectionChangeable; /**< Direction changeable flag */
    boolean               PinModeChangeable;      /**< Mode changeable flag */
} Port_PinConfigType;

/** @brief Top-level Port configuration structure */
typedef struct {
    uint32                    NumPins;            /**< Total number of pins */
    const Port_PinConfigType* PinConfigs;         /**< Pointer to pin configurations */
} Port_ConfigType;

#ifdef __cplusplus
}
#endif

#endif /* PORT_TYPES_H */
/* EOF Port_Types.h */
