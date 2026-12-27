#ifndef DIO_IP_H
#define DIO_IP_H

#include "Dio_Ip_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

Dio_Ip_LevelType Dio_Ip_ReadChannel(uint8 PortIndex, uint8 PinIndex);
void Dio_Ip_WriteChannel(uint8 PortIndex, uint8 PinIndex, Dio_Ip_LevelType Level);
Dio_Ip_PortType Dio_Ip_ReadPort(uint8 PortIndex);
void Dio_Ip_WritePort(uint8 PortIndex, Dio_Ip_PortType Level);
Dio_Ip_LevelType Dio_Ip_FlipChannel(uint8 PortIndex, uint8 PinIndex);
void Dio_Ip_MaskedWritePort(uint8 PortIndex, Dio_Ip_PortType Level, Dio_Ip_PortType Mask);

#ifdef __cplusplus
}
#endif

#endif /* DIO_IP_H */
/* EOF Dio_Ip.h */
