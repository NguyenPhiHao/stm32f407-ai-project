#ifndef DIO_TYPES_H
#define DIO_TYPES_H

#include "Std_Types.h"
#include "Dio_Cfg.h"

typedef uint16 Dio_ChannelType;
typedef uint16 Dio_PortType;
typedef uint8  Dio_LevelType;

typedef struct
{
  uint16 Mask;
  uint8  Offset;
  Dio_PortType PortIndex;
} Dio_ChannelGroupType;

typedef uint32 Dio_PortLevelType;

#endif /* DIO_TYPES_H */
/* EOF Dio_Types.h */
