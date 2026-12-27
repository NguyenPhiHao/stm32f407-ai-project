#ifndef DIO_IPC_H
#define DIO_IPC_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DIO_CHANNEL_PORT_MASK  0xF0U
#define DIO_CHANNEL_PIN_MASK   0x0FU

#define DIO_GET_PORT_INDEX(ChannelId) ((uint8)((ChannelId) >> 4U))
#define DIO_GET_PIN_INDEX(ChannelId)  ((uint8)((ChannelId) & 0x0FU))

#ifdef __cplusplus
}
#endif

#endif /* DIO_IPC_H */
/* EOF Dio_Ipc.h */
