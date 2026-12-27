#ifndef PORT_IP_TYPES_H
#define PORT_IP_TYPES_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8 Port_Ip_PinType;
typedef uint8 Port_Ip_PortType;
typedef uint32 Port_Ip_PinModeType;

typedef enum
{
    PORT_IP_PIN_IN = 0U,
    PORT_IP_PIN_OUT = 1U,
    PORT_IP_PIN_ALT = 2U,
    PORT_IP_PIN_ANALOG = 3U
} Port_Ip_PinDirectionType;

typedef enum
{
    PORT_IP_PULL_NONE = 0U,
    PORT_IP_PULL_UP = 1U,
    PORT_IP_PULL_DOWN = 2U
} Port_Ip_PullType;

typedef enum
{
    PORT_IP_PUSH_PULL = 0U,
    PORT_IP_OPEN_DRAIN = 1U
} Port_Ip_OutputModeType;

typedef enum
{
    PORT_IP_SPEED_LOW = 0U,
    PORT_IP_SPEED_MEDIUM = 1U,
    PORT_IP_SPEED_FAST = 2U,
    PORT_IP_SPEED_HIGH = 3U
} Port_Ip_SpeedType;

typedef struct
{
    Port_Ip_PinType pin;
    Port_Ip_PortType port;
    Port_Ip_PinDirectionType direction;
    Port_Ip_PullType pull;
    Port_Ip_OutputModeType outputMode;
    Port_Ip_SpeedType speed;
    Port_Ip_PinModeType altFunction;
    uint8 initLevel;
    boolean pinDirChangeable;
    boolean pinModeChangeable;
} Port_Ip_PinConfigType;

typedef struct
{
    uint16 pinCount;
    const Port_Ip_PinConfigType *pins;
} Port_Ip_ConfigType;

#ifdef __cplusplus
}
#endif

#endif /* PORT_IP_TYPES_H */
/* EOF Port_Ip_Types.h */
