#include "Dio.h"
#include "Dio_Ip.h"
#include "Dio_Ipc.h"
#if (DIO_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#include "MemMap.h"

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
  Dio_LevelType level = STD_LOW;
  uint8 portIndex = DIO_GET_PORT_INDEX(ChannelId);
  uint8 pinIndex = DIO_GET_PIN_INDEX(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (portIndex >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_READ_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID);
  }
  else
#endif
  {
    level = Dio_Ip_ReadChannel(portIndex, pinIndex);
  }
  return level;
}

void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
  uint8 portIndex = DIO_GET_PORT_INDEX(ChannelId);
  uint8 pinIndex = DIO_GET_PIN_INDEX(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (portIndex >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_WRITE_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID);
  }
  else
#endif
  {
    Dio_Ip_WriteChannel(portIndex, pinIndex, Level);
  }
}

Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
  Dio_PortLevelType portLevel = 0U;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (PortId >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_READ_PORT, DIO_E_PARAM_INVALID_PORT_ID);
  }
  else
#endif
  {
    portLevel = (Dio_PortLevelType)Dio_Ip_ReadPort((uint8)PortId);
  }
  return portLevel;
}

void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (PortId >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_WRITE_PORT, DIO_E_PARAM_INVALID_PORT_ID);
  }
  else
#endif
  {
    Dio_Ip_WritePort((uint8)PortId, (uint16)Level);
  }
}

Dio_LevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr)
{
  Dio_LevelType groupValue = 0U;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (ChannelGroupIdPtr == NULL_PTR)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_READ_CHANNEL_GROUP, DIO_E_PARAM_POINTER);
  }
  else if (ChannelGroupIdPtr->PortIndex >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_READ_CHANNEL_GROUP, DIO_E_PARAM_INVALID_GROUP);
  }
  else
#endif
  {
    Dio_PortLevelType portVal = (Dio_PortLevelType)Dio_Ip_ReadPort((uint8)ChannelGroupIdPtr->PortIndex);
    groupValue = (Dio_LevelType)((portVal & ChannelGroupIdPtr->Mask) >> ChannelGroupIdPtr->Offset);
  }
  return groupValue;
}

void Dio_WriteChannelGroup(const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (ChannelGroupIdPtr == NULL_PTR)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_WRITE_CHANNEL_GROUP, DIO_E_PARAM_POINTER);
  }
  else if (ChannelGroupIdPtr->PortIndex >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_WRITE_CHANNEL_GROUP, DIO_E_PARAM_INVALID_GROUP);
  }
  else
#endif
  {
    Dio_PortLevelType portVal = (Dio_PortLevelType)Dio_Ip_ReadPort((uint8)ChannelGroupIdPtr->PortIndex);
    Dio_PortLevelType newPortVal = (portVal & ~ChannelGroupIdPtr->Mask) | ((Level << ChannelGroupIdPtr->Offset) & ChannelGroupIdPtr->Mask);
    Dio_Ip_WritePort((uint8)ChannelGroupIdPtr->PortIndex, (uint16)newPortVal);
  }
}

#if (DIO_VERSION_INFO_API == STD_ON)
void Dio_GetVersionInfo(Std_VersionInfoType* VersionInfo)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (VersionInfo == NULL_PTR)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_GET_VERSION_INFO, DIO_E_PARAM_POINTER);
  }
  else
#endif
  {
    VersionInfo->vendorID = DIO_VENDOR_ID;
    VersionInfo->moduleID = DIO_MODULE_ID;
    VersionInfo->sw_major_version = DIO_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = DIO_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = DIO_SW_PATCH_VERSION;
  }
}
#endif

#if (DIO_FLIP_CHANNEL_API == STD_ON)
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
  Dio_LevelType level = STD_LOW;
  uint8 portIndex = DIO_GET_PORT_INDEX(ChannelId);
  uint8 pinIndex = DIO_GET_PIN_INDEX(ChannelId);

#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (portIndex >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_FLIP_CHANNEL, DIO_E_PARAM_INVALID_CHANNEL_ID);
  }
  else
#endif
  {
    level = Dio_Ip_FlipChannel(portIndex, pinIndex);
  }
  return level;
}
#endif

#if (DIO_MASKEDWRITEPORT_API == STD_ON)
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  if (PortId >= 9U)
  {
    (void)Det_ReportError(DIO_MODULE_ID, 0U, DIO_SID_MASKED_WRITE_PORT, DIO_E_PARAM_INVALID_PORT_ID);
  }
  else
#endif
  {
    Dio_Ip_MaskedWritePort((uint8)PortId, (uint16)Level, (uint16)Mask);
  }
}
#endif

#include "MemMap.h"

/* EOF Dio.c */
