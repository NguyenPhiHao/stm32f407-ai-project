#ifndef DIO_H
#define DIO_H

#include "Std_Types.h"
#include "Dio_Types.h"
#include "Dio_VersionInfo.h"

#define DIO_E_PARAM_INVALID_CHANNEL_ID  ((uint8)0x0A)
#define DIO_E_PARAM_INVALID_PORT_ID     ((uint8)0x14)
#define DIO_E_PARAM_INVALID_GROUP       ((uint8)0x1F)
#define DIO_E_PARAM_POINTER             ((uint8)0x20)

#define DIO_SID_READ_CHANNEL            ((uint8)0x00)
#define DIO_SID_WRITE_CHANNEL           ((uint8)0x01)
#define DIO_SID_READ_PORT               ((uint8)0x02)
#define DIO_SID_WRITE_PORT              ((uint8)0x03)
#define DIO_SID_READ_CHANNEL_GROUP      ((uint8)0x04)
#define DIO_SID_WRITE_CHANNEL_GROUP     ((uint8)0x05)
#define DIO_SID_GET_VERSION_INFO        ((uint8)0x12)
#define DIO_SID_FLIP_CHANNEL            ((uint8)0x11)
#define DIO_SID_MASKED_WRITE_PORT       ((uint8)0x13)

#ifdef __cplusplus
extern "C" {
#endif

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);
Dio_LevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr);
void Dio_WriteChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level);

#if (DIO_VERSION_INFO_API == STD_ON)
void Dio_GetVersionInfo(Std_VersionInfoType* VersionInfo);
#endif

#if (DIO_FLIP_CHANNEL_API == STD_ON)
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);
#endif

#if (DIO_MASKEDWRITEPORT_API == STD_ON)
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask);
#endif

#ifdef __cplusplus
}
#endif

#endif /* DIO_H */
/* EOF Dio.h */
