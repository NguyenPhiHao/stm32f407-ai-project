#include "Port_Ipc.h"
#include "MemMap.h"

void Port_Ipc_Init(const Port_Ip_ConfigType * const configPtr)
{
    Port_Ip_Init(configPtr);
}

void Port_Ipc_SetPinDirection(uint8 port, uint8 pin, Port_Ip_PinDirectionType direction)
{
    Port_Ip_SetPinDirection(port, pin, direction);
}

void Port_Ipc_RefreshPortDirection(const Port_Ip_ConfigType * const configPtr)
{
    Port_Ip_RefreshPortDirection(configPtr);
}

void Port_Ipc_SetPinMode(uint8 port, uint8 pin, uint32 mode)
{
    Port_Ip_SetPinMode(port, pin, mode);
}

/* EOF Port_Ipc.c */
