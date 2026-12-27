/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Dio_Gpio_Ip.c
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

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------|
| INCLUDES                                                                                        |
|------------------------------------------------------------------------------------------------*/

#include "Dio_Gpio_Ip.h"
#include "Dio_Gpio_Ip_VersionInfo.h"
#include "SchM_Dio.h"
#include "Common.h"

/*------------------------------------------------------------------------------------------------|
| SOURCE FILE VERSION                                                                             |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| FILE VERSION CHECK                                                                              |
|------------------------------------------------------------------------------------------------*/

#ifndef DISABLE_EXTERNAL_VERSION_CHECK
/**
 * @brief Check if Dio_Gpio_Ip.c and Dio_Gpio_Ip_Cfg.h are of the same version
 */
#if ((DIO_GPIO_IP_SW_MAJOR_VERSION != DIO_GPIO_IP_CFG_SW_MAJOR_VERSION) || \
     (DIO_GPIO_IP_SW_MINOR_VERSION != DIO_GPIO_IP_CFG_SW_MINOR_VERSION) || \
     (DIO_GPIO_IP_SW_PATCH_VERSION != DIO_GPIO_IP_CFG_SW_PATCH_VERSION))
#error "Inconsistent Software Versions of Dio_Gpio_Ip.c and Dio_Gpio_Ip_Cfg.h"
#endif
#endif

/*------------------------------------------------------------------------------------------------|
| LOCAL MACROS                                                                                    |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| EXTERN                                                                                          |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                      |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| CONSTANTS                                                                                       |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL VARIABLES                                                                                 |
|------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------------------|
| GLOBAL VARIABLES                                                                                |
|------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION PROTOTYPES                                                                       |
|------------------------------------------------------------------------------------------------*/

#define START_CODE
#include "MemMap.h"

#if (STD_ON == DIO_GPIO_IP_DEV_ERROR_DETECT)
static inline uint8 Dio_Gpio_Ip_Gpio_Ip_ValidateChannelLevel
(
    Dio_Gpio_Ip_LevelType_u8 para_Level
);

static inline uint8 Dio_Gpio_Ip_ValidateChannelForWrite
(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId
);
static inline uint8 Dio_Gpio_Ip_ValidateChannelForRead
(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId
);

static inline uint8 Dio_Gpio_Ip_ValidatePortForWrite
(
    Dio_Gpio_Ip_PortType_u8 para_PortId
);
static inline uint8 Dio_Gpio_Ip_ValidatePortForRead
(
    Dio_Gpio_Ip_PortType_u8 para_PortId
);

static inline uint8 Dio_Gpio_Ip_ValidateChannelGroupForWrite
(
    const Dio_Gpio_Ip_ChannelGroupType * para_ChannelGroup_ptr
);
static inline uint8 Dio_Gpio_Ip_ValidateChannelGroupForRead
(
    const Dio_Gpio_Ip_ChannelGroupType * para_ChannelGroup_ptr
);
#endif /* (STD_ON == DIO_GPIO_IP_DEV_ERROR_DETECT) */

#define STOP_CODE
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION                                                                                  |
|------------------------------------------------------------------------------------------------*/


#define START_CODE
#include "MemMap.h"

#if (STD_ON == DIO_GPIO_IP_DEV_ERROR_DETECT)
/**
 *  @brief          Checks if the specified channel level is valid (STD_HIGH or STD_LOW).
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            N/A
 *                  Design ID:         Dio_Gpio_Ip_Gpio_Ip_ValidateChannelLevel_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_LevelType_u8
 *  @param[in]      para_Level         Channel level parameter to be checked.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.                         
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_Gpio_Ip_ValidateChannelLevel
(
    Dio_Gpio_Ip_LevelType_u8 para_Level
)
{
    uint8 l_Return_Value = DIO_GPIO_IP_PROCESS_SUCCESS;

    if (((Dio_Gpio_Ip_LevelType_u8)STD_HIGH == para_Level) || \
        ((Dio_Gpio_Ip_LevelType_u8)STD_LOW == para_Level))
    {
        l_Return_Value = (uint8)E_OK;
    }
    else
    {
          l_Return_Value = DIO_GPIO_IP_E_PARAM_LEVEL;
    }

    return l_Return_Value;
}

/**
 *  @brief          DIO channel availability check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_ValidateChannelForWrite_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelType_u16
 *  @param[in]      para_ChannelId     Identifier of the channel to be checked.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidateChannelForWrite
(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();
     uint16 l_PortNumber_u16 = DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(para_ChannelId);
     uint8 l_PinNumber_u8 = DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(para_ChannelId);

     if (
          (para_ChannelId <= DIO_GPIO_IP_CHANNEL_NUMBER) && \
          ((Dio_Gpio_Ip_PortLevelType_u16)0 != (Dio_c_AvailablePinsForWrite_a[l_PortNumber_u16] & (1U << l_PinNumber_u8)))
     )
     {
          if ((uint32)1 == ((Dio_Gpio_Ip_g_c_Config.Dio_Gpio_Ip_c_ChannelToPartitionMap_u32_ptr[para_ChannelId] & ((uint32)1 << l_CoreId_u8)) >> l_CoreId_u8))
          {
               l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
          }
          else
          {
               l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_CONFIG;
          }
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID;
     }
     return l_Return_Value_u8;
}

/**
 *  @brief          DIO channel availability check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ValidateChannelForRead_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelType_u16
 *  @param[in]      para_ChannelId     Identifier of the channel to be checked.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidateChannelForRead
(
    Dio_Gpio_Ip_ChannelType_u16 para_ChannelId
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();
     uint16 l_PortNumber_u16 = DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(para_ChannelId);
     uint8 l_PinNumber_u8 = DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(para_ChannelId);

     if (
          (para_ChannelId <= DIO_GPIO_IP_CHANNEL_NUMBER) && \
          ((Dio_Gpio_Ip_PortLevelType_u16)0 != (Dio_c_AvailablePinsForRead_a[l_PortNumber_u16] & (1U << l_PinNumber_u8)))
     )
     {
          if ((uint32)1 == ((Dio_Gpio_Ip_g_c_Config.Dio_Gpio_Ip_c_ChannelToPartitionMap_u32_ptr[para_ChannelId] & ((uint32)1 << l_CoreId_u8)) >> l_CoreId_u8))
          {
               l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
          }
          else
          {
               l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_CONFIG;
          }
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID;
     }
     return l_Return_Value_u8;
}

/**
 *  @brief          DIO port availability check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ValidatePortForWrite_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_PortType_u8
 *  @param[in]      para_PortId        Identifier of the port to be checked.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidatePortForWrite
(
    Dio_Gpio_Ip_PortType_u8 para_PortId
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();

     if (
          (para_PortId <= DIO_GPIO_IP_NUM_PORTS_U16) && \
          ((Dio_Gpio_Ip_PortLevelType_u16)0 != (Dio_c_AvailablePinsForWrite_a[para_PortId]))
     )
     {
          if ((uint32)1 == ((Dio_Gpio_Ip_g_c_Config.Dio_Gpio_Ip_c_PortToPartitionMap_u32_ptr[para_PortId] & ((uint32)1 << l_CoreId_u8)) >> l_CoreId_u8))
          {
               l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
          }
          else
          {
               l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_CONFIG;
          }
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID;
     }
     return l_Return_Value_u8;
}

/**
 *  @brief          DIO port availability check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ValidatePortForRead_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_PortType_u8
 *  @param[in]      para_PortId        Identifier of the port to be checked.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidatePortForRead
(
    Dio_Gpio_Ip_PortType_u8 para_PortId
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();

     if (
          (para_PortId <= DIO_GPIO_IP_NUM_PORTS_U16) && \
          ((Dio_Gpio_Ip_PortLevelType_u16)0 != (Dio_c_AvailablePinsForWrite_a[para_PortId]))
     )
     {
          if ((uint32)1 == ((Dio_Gpio_Ip_g_c_Config.Dio_Gpio_Ip_c_PortToPartitionMap_u32_ptr[para_PortId] & ((uint32)1 << l_CoreId_u8)) >> l_CoreId_u8))
          {
               l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
          }
          else
          {
               l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_CONFIG;
          }
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID;
     }
     return l_Return_Value_u8;
}

/**
 *  @brief          DIO channel group validity check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ValidateChannelGroupForWrite_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelGroupType*
 *  @param[in]      para_ChannelGroup_ptr                     The channel group to be validated.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidateChannelGroupForWrite
(
    const Dio_Gpio_Ip_ChannelGroupType * para_ChannelGroup_ptr
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;

     if(
          ((uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_port) < DIO_GPIO_IP_NUM_PORTS_U16)  && \
          (Dio_c_AvailablePinsForWrite_a[(uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_port)] != (Dio_Gpio_Ip_PortLevelType_u16)0) && \
          ((uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_offset_u8) <= (uint8)16)
     )
     {
          l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_GROUP_ID;
     }
     return l_Return_Value_u8;
}

/**
 *  @brief          DIO channel group validity check.
 *
 *  @details        
 *                  Service ID:        N/A
 *                  SRS ID:            SWS_Dio_HuLa_XXXXX
 *                  Design ID:         Dio_Gpio_Ip_ValidateChannelGroupForRead_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Dio_Gpio_Ip_ChannelGroupType*
 *  @param[in]      para_ChannelGroup_ptr                     The channel group to be validated.
 *
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_PROCESS_SUCCESS               API Dio called with no error.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_CONFIG                The DIO module is not properly configured                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID    Invalid channel name requested.                           
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID       Invalid port name requested.                     
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_INVALID_GROUP         Invalid ChannelGroup id passed.                            
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_POINTER               API service called with a NULL pointer.                             
 *  @return         uint8     
 *  @retval         DIO_GPIO_IP_E_PARAM_LEVEL                 API service called with invalid channel level value.    
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline uint8 Dio_Gpio_Ip_ValidateChannelGroupForRead
(
    const Dio_Gpio_Ip_ChannelGroupType * para_ChannelGroup_ptr
)
{
     uint8 l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;

     if(
          ((uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_port) < DIO_GPIO_IP_NUM_PORTS_U16)  && \
          (Dio_c_AvailablePinsForRead_a[(uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_port)] != (Dio_Gpio_Ip_PortLevelType_u16)0) && \
          ((uint8)(para_ChannelGroup_ptr->Dio_Gpio_Ip_offset_u8) <= (uint8)16)
     )
     {
          l_Return_Value_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     }
     else
     {
          l_Return_Value_u8 = DIO_GPIO_IP_E_PARAM_INVALID_GROUP_ID;
     }
     return l_Return_Value_u8;
}
#endif /* (STD_ON == DIO_GPIO_IP_DEV_ERROR_DETECT) */

#define STOP_CODE
#include "MemMap.h"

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
)
{
     Dio_Gpio_Ip_LevelType_u8 l_LevelValue_u8 = (Dio_Gpio_Ip_LevelType_u8)STD_LOW;
     uint16 l_PortNumber_u16 = DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(para_ChannelId);
     uint8 l_PinNumber_u8 = DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(para_ChannelId);

     DIO_IP_DEV_ASSERT(NULL_PTR != para_ErrorCode_ptr);

     *para_ErrorCode_ptr = Dio_Gpio_Ip_ValidateChannelForRead(para_ChannelId);
     if (DIO_GPIO_IP_PROCESS_SUCCESS == *para_ErrorCode_ptr)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_01();

          if(0U == Port_Hw_ReadDir(l_PortNumber_u16, l_PinNumber_u8))
          {    
               /* Current is Input dir */
               l_LevelValue_u8 = (Dio_Gpio_Ip_LevelType_u8)Port_Hw_ReadInputPin(l_PortNumber_u16, l_PinNumber_u8);
          }
          else if(1U == Port_Hw_ReadDir(l_PortNumber_u16, l_PinNumber_u8))
          {
               /* Current is Output dir */
               l_LevelValue_u8 = (Dio_Gpio_Ip_LevelType_u8)Port_Hw_ReadOutputPin(l_PortNumber_u16, l_PinNumber_u8);
          }

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_01();
     }

     return l_LevelValue_u8;
}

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
 *  @retval         l_ErrorCode_u8     Return Error code for IPC layer.                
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
)
{
     uint8 l_ErrorCode_u8 ;
     uint16 l_PortNumber_u16 = DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(para_ChannelId_u16);
     uint8 l_PinNumber_u8 = DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(para_ChannelId_u16);

     l_ErrorCode_u8 = Dio_Gpio_Ip_ValidateChannelForWrite(para_ChannelId_u16);
     DIO_IP_DEV_ASSERT(E_OK == Dio_Gpio_Ip_Gpio_Ip_ValidateChannelLevel(para_Level_u8));

     if (DIO_GPIO_IP_PROCESS_SUCCESS == l_ErrorCode_u8)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_02();

          if((Dio_Gpio_Ip_LevelType_u8)STD_HIGH == para_Level_u8)
          {    
               Port_Hw_SetPin(l_PortNumber_u16, l_PinNumber_u8);
          }
          else if((Dio_Gpio_Ip_LevelType_u8)STD_LOW == para_Level_u8)
          {
               Port_Hw_ResetPin(l_PortNumber_u16, l_PinNumber_u8);
          }

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_02();
     }

     return l_ErrorCode_u8;
}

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
)
{
     Dio_Gpio_Ip_PortLevelType_u16 l_LevelPortValue_u16 = 0U;
     Dio_Gpio_Ip_LevelType_u8 l_LevelPinValue_u8 = 0U;
     uint8 l_PinIndex_u8 = 0U;
     uint8 l_Error_u8;

     DIO_IP_DEV_ASSERT(NULL_PTR != para_ErrorCode_ptr);

     *para_ErrorCode_ptr = Dio_Gpio_Ip_ValidatePortForRead(para_PortId);
     if (DIO_GPIO_IP_PROCESS_SUCCESS == *para_ErrorCode_ptr)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_04();

          for(l_PinIndex_u8 = 0U; l_PinIndex_u8 <= DIO_GPIO_IP_MAX_CHANNEL_ID; l_PinIndex_u8 ++)
          {
               l_LevelPinValue_u8 = Dio_Gpio_Ip_ReadChannel((uint16)(para_PortId*16 + l_PinIndex_u8), &l_Error_u8);
               l_LevelPortValue_u16 |= (l_LevelPinValue_u8 << l_PinIndex_u8);
          }

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_04();
     }

#if (STD_ON == DIO_GPIO_IP_READZERO_UNDEFINEDPORTS)
    l_LevelPortValue_u16 =(Dio_Gpio_Ip_PortLevelType_u16)(l_LevelPortValue_u16 & Dio_c_AvailablePinsForRead_a[para_PortId]);
#endif

     return l_LevelPortValue_u16;
}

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
)
{
     uint8 l_ErrorCode_u8;

     l_ErrorCode_u8 = Dio_Gpio_Ip_ValidatePortForWrite(para_PortId_u8);

     if (DIO_GPIO_IP_PROCESS_SUCCESS == l_ErrorCode_u8)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_05();

          Port_Hw_WritePort(para_PortId_u8, para_PortLevel_u16);

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_06();
     }

     return l_ErrorCode_u8;
}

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
)
{
     Dio_Gpio_Ip_PortLevelType_u16 l_LevelPortValue_u16 = 0U;
     Dio_Gpio_Ip_LevelType_u8 l_LevelPinValue_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_GroupIndex_u8 = 0U;
     uint8 l_PinIndex_u8 = 0U;
     uint8 l_Error_u8 = 0U;
     uint8 l_CheckGroup_u8 = 0U;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();

     DIO_IP_DEV_ASSERT(NULL_PTR != c_ChannelGroupId_ptr);
     DIO_IP_DEV_ASSERT(NULL_PTR != para_ErrorCode_ptr);

     *para_ErrorCode_ptr = Dio_Gpio_Ip_ValidateChannelGroupForRead(c_ChannelGroupId_ptr);

     if (DIO_GPIO_IP_PROCESS_SUCCESS == *para_ErrorCode_ptr)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_06();

          for(l_GroupIndex_u8 = 0U; l_GroupIndex_u8 < Dio_Gpio_Ip_g_c_Config.NumChannelGroups_u8; l_GroupIndex_u8 ++)
          {
               if (Dio_c_ChannelGroupsListForEachPartition_ptr[l_CoreId_u8][l_GroupIndex_u8] == c_ChannelGroupId_ptr)
               {
                    l_CheckGroup_u8 = 1U;
               }
          }

          if (1U == l_CheckGroup_u8)
          {
               for(l_PinIndex_u8 = 0U; l_PinIndex_u8 <= DIO_GPIO_IP_MAX_CHANNEL_ID; l_PinIndex_u8 ++)
               {
                    if (((c_ChannelGroupId_ptr->Dio_Gpio_Ip_mask >> l_PinIndex_u8)&0x01U) == 1U)
                    {
                         l_LevelPinValue_u8 = Dio_Gpio_Ip_ReadChannel((uint16)(16U*c_ChannelGroupId_ptr->Dio_Gpio_Ip_port + l_PinIndex_u8), &l_Error_u8);
                         l_LevelPortValue_u16 |= (l_LevelPinValue_u8 << l_PinIndex_u8);
                    }
               }
          }

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_06();
     }

     return l_LevelPortValue_u16;
}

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
)
{
     Dio_Gpio_Ip_LevelType_u8 l_LevelPinValue_u8 = DIO_GPIO_IP_PROCESS_SUCCESS;
     uint8 l_GroupIndex_u8 = 0U;
     uint8 l_PinIndex_u8 = 0U;
     uint8 l_Error_u8 = 0U;
     uint8 l_CheckGroup_u8 = 0U;
     uint8 l_CoreId_u8 = (uint8)Dio_Gpio_Ip_GetCoreID();

     DIO_IP_DEV_ASSERT(NULL_PTR != c_ChannelGroupId_ptr);

     l_Error_u8 = Dio_Gpio_Ip_ValidateChannelGroupForWrite(c_ChannelGroupId_ptr);

     if (DIO_GPIO_IP_PROCESS_SUCCESS == l_Error_u8)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_06();

          for(l_GroupIndex_u8 = 0; l_GroupIndex_u8 < Dio_Gpio_Ip_g_c_Config.NumChannelGroups_u8; l_GroupIndex_u8 ++)
          {
               if (Dio_c_ChannelGroupsListForEachPartition_ptr[l_CoreId_u8][l_GroupIndex_u8] == c_ChannelGroupId_ptr)
               {
                    l_CheckGroup_u8 = 1U;
               }
          }

          if (1U == l_CheckGroup_u8)
          {
               for(l_PinIndex_u8 = 0U; l_PinIndex_u8 <= DIO_GPIO_IP_MAX_CHANNEL_ID; l_PinIndex_u8 ++)
               {
                    if (((c_ChannelGroupId_ptr->Dio_Gpio_Ip_mask >> l_PinIndex_u8)&0x01U) == 1U)
                    {
                         (void)Dio_Gpio_Ip_WriteChannel((uint16)(16U*c_ChannelGroupId_ptr->Dio_Gpio_Ip_port + l_PinIndex_u8), (uint8)((para_Level_u16 >> l_PinIndex_u8)&0x01U));
                    }
               }
          }

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_06();
     }

     return l_Error_u8;
}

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
)
{
     Dio_Gpio_Ip_LevelType_u8 l_Level_u8 =  (Dio_Gpio_Ip_LevelType_u8)STD_LOW;
     uint16 l_PortNumber_u16 = DIO_GPIO_IP_GET_PORTNUMBER_FROM_CHANNELID(para_ChannelId);
     uint8 l_PinNumber_u8 = DIO_GPIO_IP_GET_PINNUMBER_FROM_CHANNELID(para_ChannelId);

     *para_ErrorCode_ptr = Dio_Gpio_Ip_ValidateChannelForWrite(para_ChannelId);

     if (DIO_GPIO_IP_PROCESS_SUCCESS == *para_ErrorCode_ptr)
     {
          SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_03();

          Port_Hw_TogglePin(l_PortNumber_u16, l_PinNumber_u8);
          l_Level_u8 = (Dio_Gpio_Ip_LevelType_u8)Port_Hw_ReadOutputPin(l_PortNumber_u16, l_PinNumber_u8);

          SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_03();
     }

     return l_Level_u8;
}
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
)
{
     uint8 l_Error_u8 = 0U;
     uint8 l_PinIndex_u8 = 0U;
     l_Error_u8 = Dio_Gpio_Ip_WritePort(para_PortId_u8, para_Level_u16);

     for(l_PinIndex_u8 = 0U; l_PinIndex_u8 <= DIO_GPIO_IP_MAX_CHANNEL_ID; l_PinIndex_u8 ++)
     {
          if (((para_Mask_u16 >> l_PinIndex_u8)&0x01U) == 1U)
          {
               Port_Hw_ResetPin(para_PortId_u8, (uint16)l_PinIndex_u8);
          }
     }

     return l_Error_u8;
}
#endif /* (STD_ON == DIO_GPIO_IP_MASKEDWRITEPORT_API) */

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

/* EOF Port.h -----------------------------------------------------------------------------------*/