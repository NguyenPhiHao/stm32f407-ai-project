#ifndef DIO_IP_TYPES_H
#define DIO_IP_TYPES_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint16 Dio_Ip_PortType;
typedef uint8  Dio_Ip_ChannelType;
typedef uint8  Dio_Ip_LevelType;

typedef struct
{
  uint32 PortBaseAddress;
} Dio_Ip_PortConfigType;

typedef struct
{
  uint16 Mask;
  uint8  Offset;
  uint8  PortIndex;
} Dio_Ip_ChannelGroupType;

#ifdef __cplusplus
}
#endif

#endif /* DIO_IP_TYPES_H */
/* EOF Dio_Ip_Types.h */
