#ifndef PORT_TYPES_H
#define PORT_TYPES_H

#include "Std_Types.h"
#include "Port_Ip_Types.h"

typedef uint8 Port_PinType;
typedef uint32 Port_PinModeType;

typedef Port_Ip_PinDirectionType Port_PinDirectionType;

typedef struct
{
    uint16 pinCount;
    const Port_Ip_PinConfigType *pins;
} Port_ConfigType;

#define PORT_E_PARAM_PIN        (0x0AU)
#define PORT_E_DIRECTION_UNCHANGEABLE (0x0BU)
#define PORT_E_PARAM_CONFIG     (0x0CU)
#define PORT_E_PARAM_INVALID_MODE (0x0DU)
#define PORT_E_MODE_UNCHANGEABLE  (0x0EU)
#define PORT_E_UNINIT           (0x0FU)
#define PORT_E_PARAM_POINTER    (0x10U)

#endif /* PORT_TYPES_H */
/* EOF Port_Types.h */
