/**
 * @file Port.h
 * @brief AUTOSAR R25-11 Port Driver High-Level Header
 * @note Module ID 124
 */

#ifndef PORT_H
#define PORT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Std_Types.h"
#include "Port_Types.h"
#include "Port_VersionInfo.h"

/* DET Error Codes [SWS_Port_00140 / SWS_Port_00141 etc.] */
#define PORT_E_PARAM_PIN          (0x0AU)
#define PORT_E_DIRECTION_UNCHANGEABLE (0x0BU)
#define PORT_E_PARAM_CONFIG       (0x0CU)
#define PORT_E_PARAM_INVALID_MODE (0x0DU)
#define PORT_E_MODE_UNCHANGEABLE  (0x0EU)
#define PORT_E_UNINIT             (0x0FU)
#define PORT_E_PARAM_POINTER      (0x10U)

/* API Service IDs */
#define PORT_INIT_SID                 (0x00U)
#define PORT_SETPINDIRECTION_SID      (0x01U)
#define PORT_REFRESHPORTDIRECTION_SID (0x02U)
#define PORT_GETVERSIONINFO_SID       (0x03U)
#define PORT_SETPINMODE_SID           (0x04U)

/**
 * @brief Initializes the Port Driver module.
 * @param[in] ConfigPtr Pointer to configuration set.
 * @note [SWS_Port_00041], [SWS_Port_00055]
 */
void Port_Init(const Port_ConfigType* ConfigPtr);

/**
 * @brief Sets the port pin direction at runtime.
 * @param[in] Pin Pin ID.
 * @param[in] Direction Port Pin Direction.
 */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);

/**
 * @brief Refreshes port direction.
 * @param[in] ConfigPtr Pointer to configuration set.
 */
void Port_RefreshPortDirection(const Port_ConfigType* ConfigPtr);

/**
 * @brief Returns the version information of this module.
 * @param[out] versioninfo Pointer to where to store version info.
 */
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo);

/**
 * @brief Sets the port pin mode at runtime.
 * @param[in] Pin Pin ID.
 * @param[in] Mode New Port Pin mode to be set.
 */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_H */
/* EOF Port.h */
