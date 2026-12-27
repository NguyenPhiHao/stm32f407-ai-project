#ifndef PORT_H
#define PORT_H

#include "Port_Types.h"
#include "Port_Cfg.h"
#include "Port_VersionInfo.h"

#ifdef __cplusplus
extern "C" {
#endif

void Port_Init(const Port_ConfigType* ConfigPtr);
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);
void Port_RefreshPortDirection(void);
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo);
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);

#ifdef __cplusplus
}
#endif

#endif /* PORT_H */
/* EOF Port.h */
