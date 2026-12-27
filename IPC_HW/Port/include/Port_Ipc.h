#ifndef PORT_IPC_H
#define PORT_IPC_H

#include "Port_Ip.h"

#ifdef __cplusplus
extern "C" {
#endif

void Port_Ipc_Init(const Port_Ip_ConfigType * const configPtr);
void Port_Ipc_SetPinDirection(uint8 port, uint8 pin, Port_Ip_PinDirectionType direction);
void Port_Ipc_RefreshPortDirection(const Port_Ip_ConfigType * const configPtr);
void Port_Ipc_SetPinMode(uint8 port, uint8 pin, uint32 mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_IPC_H */
/* EOF Port_Ipc.h */
