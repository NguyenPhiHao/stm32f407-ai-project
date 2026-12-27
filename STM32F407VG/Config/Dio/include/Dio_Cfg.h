#ifndef DIO_CFG_H
#define DIO_CFG_H

#include "Std_Types.h"

#define DIO_DEV_ERROR_DETECT       STD_ON
#define DIO_VERSION_INFO_API       STD_ON
#define DIO_FLIP_CHANNEL_API       STD_ON
#define DIO_MASKEDWRITEPORT_API    STD_ON

#define DIO_CONF_CHANNELS          16U

/* Symbolic names for channels based on port index (high nibble) and pin index (low nibble) */
#define DioConf_DioChannel_PA0     ((Dio_ChannelType)0x00U)
#define DioConf_DioChannel_PA1     ((Dio_ChannelType)0x01U)
#define DioConf_DioChannel_PA2     ((Dio_ChannelType)0x02U)
#define DioConf_DioChannel_PA3     ((Dio_ChannelType)0x03U)
#define DioConf_DioChannel_PA4     ((Dio_ChannelType)0x04U)
#define DioConf_DioChannel_PA5     ((Dio_ChannelType)0x05U)
#define DioConf_DioChannel_PA6     ((Dio_ChannelType)0x06U)
#define DioConf_DioChannel_PA7     ((Dio_ChannelType)0x07U)
#define DioConf_DioChannel_PA8     ((Dio_ChannelType)0x08U)
#define DioConf_DioChannel_PA9     ((Dio_ChannelType)0x09U)
#define DioConf_DioChannel_PA10    ((Dio_ChannelType)0x0AU)
#define DioConf_DioChannel_PA11    ((Dio_ChannelType)0x0BU)
#define DioConf_DioChannel_PA12    ((Dio_ChannelType)0x0CU)
#define DioConf_DioChannel_PA13    ((Dio_ChannelType)0x0DU)
#define DioConf_DioChannel_PA14    ((Dio_ChannelType)0x0EU)
#define DioConf_DioChannel_PA15    ((Dio_ChannelType)0x0FU)

#define DioConf_DioChannel_PB0     ((Dio_ChannelType)0x10U)
#define DioConf_DioChannel_PB1     ((Dio_ChannelType)0x11U)
#define DioConf_DioChannel_PB2     ((Dio_ChannelType)0x12U)
#define DioConf_DioChannel_PB3     ((Dio_ChannelType)0x13U)
#define DioConf_DioChannel_PB4     ((Dio_ChannelType)0x14U)
#define DioConf_DioChannel_PB5     ((Dio_ChannelType)0x15U)
#define DioConf_DioChannel_PB6     ((Dio_ChannelType)0x16U)
#define DioConf_DioChannel_PB7     ((Dio_ChannelType)0x17U)
#define DioConf_DioChannel_PB8     ((Dio_ChannelType)0x18U)
#define DioConf_DioChannel_PB9     ((Dio_ChannelType)0x19U)
#define DioConf_DioChannel_PB10    ((Dio_ChannelType)0x1AU)
#define DioConf_DioChannel_PB11    ((Dio_ChannelType)0x1BU)
#define DioConf_DioChannel_PB12    ((Dio_ChannelType)0x1CU)
#define DioConf_DioChannel_PB13    ((Dio_ChannelType)0x1DU)
#define DioConf_DioChannel_PB14    ((Dio_ChannelType)0x1EU)
#define DioConf_DioChannel_PB15    ((Dio_ChannelType)0x1FU)

#define DioConf_DioChannel_PC0     ((Dio_ChannelType)0x20U)
#define DioConf_DioChannel_PC1     ((Dio_ChannelType)0x21U)
#define DioConf_DioChannel_PC2     ((Dio_ChannelType)0x22U)
#define DioConf_DioChannel_PC3     ((Dio_ChannelType)0x23U)
#define DioConf_DioChannel_PC4     ((Dio_ChannelType)0x24U)
#define DioConf_DioChannel_PC5     ((Dio_ChannelType)0x25U)
#define DioConf_DioChannel_PC6     ((Dio_ChannelType)0x26U)
#define DioConf_DioChannel_PC7     ((Dio_ChannelType)0x27U)
#define DioConf_DioChannel_PC8     ((Dio_ChannelType)0x28U)
#define DioConf_DioChannel_PC9     ((Dio_ChannelType)0x29U)
#define DioConf_DioChannel_PC10    ((Dio_ChannelType)0x2AU)
#define DioConf_DioChannel_PC11    ((Dio_ChannelType)0x2BU)
#define DioConf_DioChannel_PC12    ((Dio_ChannelType)0x2CU)
#define DioConf_DioChannel_PC13    ((Dio_ChannelType)0x2DU)
#define DioConf_DioChannel_PC14    ((Dio_ChannelType)0x2EU)
#define DioConf_DioChannel_PC15    ((Dio_ChannelType)0x2FU)

#define DioConf_DioChannel_PD0     ((Dio_ChannelType)0x30U)
#define DioConf_DioChannel_PD1     ((Dio_ChannelType)0x31U)
#define DioConf_DioChannel_PD2     ((Dio_ChannelType)0x32U)
#define DioConf_DioChannel_PD3     ((Dio_ChannelType)0x33U)
#define DioConf_DioChannel_PD4     ((Dio_ChannelType)0x34U)
#define DioConf_DioChannel_PD5     ((Dio_ChannelType)0x35U)
#define DioConf_DioChannel_PD6     ((Dio_ChannelType)0x36U)
#define DioConf_DioChannel_PD7     ((Dio_ChannelType)0x37U)
#define DioConf_DioChannel_PD8     ((Dio_ChannelType)0x38U)
#define DioConf_DioChannel_PD9     ((Dio_ChannelType)0x39U)
#define DioConf_DioChannel_PD10    ((Dio_ChannelType)0x3AU)
#define DioConf_DioChannel_PD11    ((Dio_ChannelType)0x3BU)
#define DioConf_DioChannel_PD12    ((Dio_ChannelType)0x3CU)
#define DioConf_DioChannel_PD13    ((Dio_ChannelType)0x3DU)
#define DioConf_DioChannel_PD14    ((Dio_ChannelType)0x3EU)
#define DioConf_DioChannel_PD15    ((Dio_ChannelType)0x3FU)

#define DioConf_DioPort_PA         ((Dio_PortType)0U)
#define DioConf_DioPort_PB         ((Dio_PortType)1U)
#define DioConf_DioPort_PC         ((Dio_PortType)2U)
#define DioConf_DioPort_PD         ((Dio_PortType)3U)
#define DioConf_DioPort_PE         ((Dio_PortType)4U)
#define DioConf_DioPort_PF         ((Dio_PortType)5U)
#define DioConf_DioPort_PG         ((Dio_PortType)6U)
#define DioConf_DioPort_PH         ((Dio_PortType)7U)
#define DioConf_DioPort_PI         ((Dio_PortType)8U)

#endif /* DIO_CFG_H */
/* EOF Dio_Cfg.h */
