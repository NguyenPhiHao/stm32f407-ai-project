/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Dio_Gpio_Ip.h
 *
 * Description: Implementation of Dio_Gpio_Ip IP Level layer
 *              
 * AutoSAR Version:         4.4.0
 *
 * Compiler: GCC IAR
 *
 * Revision:
 *              Version         Date                Change History
 *              0.9.0          07/04/2024           Initial version
 *
 **********************************************************************************************************************/

#ifndef DIO_GPIO_IP_H
#define DIO_GPIO_IP_H

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------|
| INCLUDES                                                                                        |
|------------------------------------------------------------------------------------------------*/

#include "Port_Hw.h"
#include "Dio_Gpio_Ip_Cfg.h"


/*------------------------------------------------------------------------------------------------|
| SOURCE FILE VERSION                                                                             |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| FILE VERSION CHECK                                                                              |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL MACROS                                                                                    |
|------------------------------------------------------------------------------------------------*/

/**
 * @brief  API Dio called with no error.
 */
#define DIO_GPIO_IP_PROCESS_SUCCESS                     (uint8)(0x00U)

/**
* @brief   The DIO module is not properly configured
*/
#define DIO_GPIO_IP_E_PARAM_CONFIG                      (uint8)(0xF0)

/**
* @brief   Invalid channel name requested.
* @details SRS ID:     SWS_Dio_HuLa_XXXXX
*          Design ID:  N/A
*/
#define DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID          (uint8)(0x0A)

/**
* @brief   Invalid port name requested.
* @details SRS ID:     SWS_Dio_HuLa_XXXXX
*          Design ID:  N/A
*/
#define DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID             (uint8)(0x14)

/**
* @brief   Invalid ChannelGroup id passed.
* @details SRS ID:     SWS_Dio_HuLa_XXXXX
*          Design ID:  N/A
*/
#define DIO_GPIO_IP_E_PARAM_INVALID_GROUP_ID              (uint8)(0x1F)

/**
* @brief   API service called with a NULL pointer.
* @details SRS ID:     SWS_Dio_HuLa_XXXXX
*          Design ID:  N/A
*/
#define DIO_GPIO_IP_E_PARAM_POINTER                     (uint8)(0x20)

/**
* @brief   API service called with invalid channel level value.
*/
#define DIO_GPIO_IP_E_PARAM_LEVEL                      (uint8)(0x21)

/**
 * @brief  Dio_GetCoreID
 *
 */
#if (STD_ON == DIO_GPIO_IP_MULTICORE_ENABLED)
    #define Dio_Gpio_Ip_GetCoreID() ((uint8)OsIf_GetCoreID())
#else
    #define Dio_Gpio_Ip_GetCoreID() ((uint8)0UL)
#endif

#define DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(ChannelId)  (uint8)((uint16)ChannelId / 16U)
#define DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(ChannelId)   (uint16)((uint16)ChannelId % 16U)

/*------------------------------------------------------------------------------------------------|
| LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                      |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| EXTERN                                                                                          |
|------------------------------------------------------------------------------------------------*/

 /*-----------------------------------------------------------------------------------------------|
| LOCAL CONSTANTS                                                                                 |
|------------------------------------------------------------------------------------------------*/

#define START_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
    DIO_IP_CONFIG_PC
#define STOP_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| LOCAL VARIABLES                                                                                 |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| GLOBAL VARIABLES                                                                                |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION PROTOTYPES                                                                       |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION                                                                                  |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL MACROS                                                                                    |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| GLOBAL FUNCTION                                                                                 |
|------------------------------------------------------------------------------------------------*/

#define START_CODE
#include "MemMap.h"
/**
 *  @brief          This returns the value of the DIO channel and Error code.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ReadChannel_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelType_u16    
 *  @param[in]      para_ChannelId                    Channel ID.
 *  @arg            uint8*    
 *  @param[in]      para_ErrorCode_ptr                Pointer to get Error code.
 *
 *  @return         Dio_Gpio_Ip_LevelType_u8          Returns the level of the corresponding pin as @p STD_HIGH or @p STD_LOW.
 *  @retval         STD_HIGH                          The logical level of the corresponding pin is 1.
 *  @retval         STD_LOW                           The logical level of the corresponding pin is 0.                         
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
Dio_Gpio_Ip_LevelType_u8 Dio_Gpio_Ip_ReadChannel(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId,
    uint8 *para_ErrorCode_ptr
);

/**
 *  @brief          This sets the level of a channel.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Ipc_WriteChannel_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Ipc_ChannelType_u16
 *  @param[in]      para_ChannelId_u16          Specifies the required channel id.
 *  @arg            Dio_Ipc_LevelType_u8
 *  @param[in]      para_Level_u8              The level of the corresponding pin as @p STD_HIGH or @p STD_LOW.
 *
 *  @return         uint8            
 *  @retval         l_ErrorCode_u8     Return Error code for ILC layer.                
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Dio_Gpio_Ip_WriteChannel(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId_u16, 
    Dio_Gpio_Ip_LevelType_u8 para_Level_u8
);

/**
 *  @brief          This returns the value of the DIO port and Error code.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ReadPort_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Dio_Gpio_Ip_PortType_u8    
 *  @param[in]      para_PortId                       Port ID.
 *  @arg            uint8*    
 *  @param[in]      para_ErrorCode_ptr                Pointer to get Error code.
 *
 *  @return         Dio_Gpio_Ip_PortLevelType_u16     Levels of all channels of specified port. 
 *  @retval         l_PortLevel_Value_u16
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
Dio_Gpio_Ip_PortLevelType_u16 Dio_Gpio_Ip_ReadPort(
    Dio_Gpio_Ip_PortType_u8 para_PortId,
    uint8 *para_ErrorCode_ptr
);

/**
 *  @brief          Service to set a value of the port.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_WritePort_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_PortType_u8
 *  @param[in]      para_PortId_u8                  Specifies the required port id.
 *  @arg            Dio_Gpio_Ip_PortLevelType_u16
 *  @param[in]      para_PortLevel_u16              Specifies the required levels for the port pins.
 *
 *  @return         uint8     
 *  @retval         l_ErrorCode_Value_u8            Return Error code for IPC layer.   
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Dio_Gpio_Ip_WritePort(
    Dio_Gpio_Ip_PortType_u8 para_PortId_u8, 
    Dio_Gpio_Ip_PortLevelType_u16 para_PortLevel_u16
);

/**
 *  @brief          This service reads a subset of the adjoining bits of a port
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ReadChannelGroup_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelGroupType*
 *  @param[in]      ChannelGroupIdPtr              Pointer to ChannelGroup
 *  @arg            uint8 *
 *  @param[in]      para_ErrorCode_ptr             Pointer to get ErrorCode
 *
 *  @return         Dio_Gpio_Ip_PortLevelType_u16  Level of a subset of the adjoining bits of a port
 *  @retval         l_Return_Value_u16             Port level
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
Dio_Gpio_Ip_PortLevelType_u16 Dio_Gpio_Ip_ReadChannelGroup(
    const Dio_Gpio_Ip_ChannelGroupType *c_ChannelGroupId_ptr,
    uint8 *para_ErrorCode_ptr
);

/**
 *  @brief          Service to set a subset of the adjoining bits of a port to a specified level.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_WriteChannelGroup_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelGroupType*
 *  @param[in]      c_ChannelGroupId_ptr              Pointer to ChannelGroup
 *  @arg            Dio_Gpio_Ip_PortLevelType_u16
 *  @param[in]      para_Level_u16                    Level to write channel group
 *
 *  @return         uint8      
 *  @retval         l_ErrorCode_Value_u8              Return to get ErrorCode
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Dio_Gpio_Ip_WriteChannelGroup(
    const Dio_Gpio_Ip_ChannelGroupType *c_ChannelGroupId_ptr ,
    Dio_Gpio_Ip_PortLevelType_u16  para_Level_u16
);

#if (STD_ON == DIO_GPIO_IP_FLIP_CHANNEL_API)
/**
 *  @brief          Service to Inverts the level of a channel.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_FlipChannel_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelType_u16    
 *  @param[in]      para_ChannelId                    Channel ID.
 *  @arg            uint8*    
 *  @param[in]      para_ErrorCode_ptr                Pointer to get Error code.
 *
 *  @return         Dio_Gpio_Ip_LevelType_u8          Returns the level of the corresponding pin as @p STD_HIGH or @p STD_LOW.
 *  @retval         STD_HIGH                          The logical level of the corresponding pin is 1.
 *  @retval         STD_LOW                           The logical level of the corresponding pin is 0.                         
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
Dio_Gpio_Ip_LevelType_u8 Dio_Gpio_Ip_FlipChannel(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId,
    uint8 *para_ErrorCode_ptr
);
#endif /* (STD_ON == DIO_GPIO_IP_FLIP_CHANNEL_API) */

#if (STD_ON == DIO_GPIO_IP_MASKEDWRITEPORT_API)
/**
 *  @brief          DIO Mask write port using mask.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_MaskedWritePort_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_PortType_u8
 *  @param[in]      para_PortId_u8              Specifies the required port id.
 *  @arg            Dio_Gpio_Ip_PortLevelType_u16
 *  @param[in]      para_Level_u16              Specifies the required levels for the port pins.
 *  @arg            Dio_Gpio_Ip_PortLevelType_u16
 *  @param[in]      para_Mask_u16               Specifies the Mask value of the port.
 *
 *  @return         uint8     
 *  @retval         l_ErrorCode_u8              Return Error code.   
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Dio_Gpio_Ip_MaskedWritePort
(
    Dio_Gpio_Ip_PortType_u8 para_PortId_u8,
    Dio_Gpio_Ip_PortLevelType_u16 para_Level_u16,
    Dio_Gpio_Ip_PortLevelType_u16 para_Mask_u16
);
#endif /* (STD_ON == DIO_GPIO_IP_MASKEDWRITEPORT_API) */

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* DIO_GPIO_IP_H */

/* EOF Port.h -----------------------------------------------------------------------------------*/
