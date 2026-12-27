#ifndef PORT_IP_H
#define PORT_IP_H

#include "Port_Ip_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

void Port_Ip_Init(const Port_Ip_ConfigType * const configPtr);
void Port_Ip_SetPinDirection(Port_Ip_PortType port, Port_Ip_PinType pin, Port_Ip_PinDirectionType direction);
void Port_Ip_RefreshPortDirection(const Port_Ip_ConfigType * const configPtr);
void Port_Ip_SetPinMode(Port_Ip_PortType port, Port_Ip_PinType pin, Port_Ip_PinModeType mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_IP_H */
/* EOF Port_Ip.h */
