/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 * 
 * File Name: Port_Gpio_Ip.h
 *
 * Description: Implementation of Port_Gpio_Ip IP Level layer
 *              
 * AutoSAR Version:         4.4.0
 *
 * Compiler: GCC IAR GHS TASKING
 *
 * Revision:
 *              Version         Date                Change History
 *              0.0.1          07/05/2026           Initial version
 *
 **********************************************************************************************************************/

#ifndef PORT_GPIO_IP_H
#define PORT_GPIO_IP_H

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------|
| INCLUDES                                                                                        |
|------------------------------------------------------------------------------------------------*/

#include "Port_Hw.h"
#include "Port_Gpio_Ip_Cfg.h"

#include "Port_Ipc.h"       //Temp
#include "Std_Types.h"      //Temp


/*------------------------------------------------------------------------------------------------|
| SOURCE FILE VERSION                                                                             |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| FILE VERSION CHECK                                                                              |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL MACROS                                                                                    |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| MACROS                                                                                          |
|------------------------------------------------------------------------------------------------*/
#define PORT_GPIO_IP_SET_PIN_DIRECTION_API          PORT_IPC_SET_PIN_DIRECTION_API      /* Adds / removes the service Port_SetPinDirection() from the code */
#define PORT_GPIO_IP_REFRESH_PORT_DIRECTION_API     PORT_IPC_REFRESH_PORT_DIRECTION_API /* Adds / removes the service Port_RefreshPortDirection() from the code */
#define PORT_GPIO_IP_SET_PIN_MODE_API               PORT_IPC_SET_PIN_MODE_API           /* Adds / removes the service Port_SetPinMode() from the code */
#define PORT_GPIO_IP_RESET_PIN_MODE_API             PORT_IPC_RESET_PIN_MODE_API         /* [ECUC_Dio_xxxxx] */


// #define PORT_GPIO_IP_PROCESS_SUCCESS            (uint8)(0x00U)  /*  API Port called with no error. */
// #define PORT_GPIO_IP_INVALID_MODE               (uint8)(0x0DU)  /* API Port_Gpio_Ip_SetPinMode service called when mode is invalid.  */
// #define PORT_GPIO_IP_MODE_UNCHANGEABLE          (uint8)(0x0EU)  /* API Port_Gpio_Ip_SetPinMode service called when mode is unchangeable.  */
// #define PORT_GPIO_IP_DIRECTION_UNCHANGEABLE     (uint8)(0x0BU)  /* API Port_Gpio_Ip_SetPinDirection service called when direction is unchangeable.  */
// #define PORT_GPIO_IP_CONFIG                     (uint8)(0x11U)  /* API Port service called when PinId is not existed in config set.  */
// #define PORT_GPIO_IP_INVALID_DIRECTION          (uint8)(0x12U)  /* API Port_Gpio_Ip_SetPinDirection service called when direction is invalid.  */
// #define PORT_GPIO_IP_UNINIT                     (uint8)(0x0FU)  /* API service called when port driver haven't initialized before.  */

/*------------------------------------------------------------------------------------------------|
| MACROS GPIO IPC ->IP                                                                                 |
|------------------------------------------------------------------------------------------------*/
#define PORT_GPIO_IP_PROCESS_SUCCESS         PORT_GPIO_IPC_PROCESS_SUCCESS       /* API Port called with no error. */
#define PORT_GPIO_IP_INVALID_MODE            PORT_GPIO_IPC_INVALID_MODE          /* API Port_Gpio__SetPinMode service called when mode is invalid. */
#define PORT_GPIO_IP_MODE_UNCHANGEABLE       PORT_GPIO_IPC_MODE_UNCHANGEABLE     /* API Port_Gpio_SetPinMode service called when mode is unchangeable. */
#define PORT_GPIO_IP_DIRECTION_UNCHANGEABLE  PORT_GPIO_IPC_DIRECTION_UNCHANGEABLE/* API Port_Gpio_SetPinDirection service called when direction is unchangeable. */
#define PORT_GPIO_IP_CONFIG                  PORT_GPIO_IPC_CONFIG                /* API Port service called when PinId is not existed in config set. */
#define PORT_GPIO_IP_INVALID_DIRECTION       PORT_GPIO_IPC_INVALID_DIRECTION     /* API Port_Gpio_SetPinDirection service called when direction is invalid. */
#define PORT_GPIO_IP_UNINIT                  PORT_GPIO_IPC_UNINIT                /* API service called when port driver haven't initialized before. */      



/* Direction of Pin definition  */
#define PORT_GPIO_IP_PIN_IN    (0U)
#define PORT_GPIO_IP_PIN_OUT   (1U)
#define PORT_GPIO_IP_PIN_INOUT (2U)

/* Port pin input enable selection.  */
#define PORT_GPIO_IP_PIN_OUT_OFF (0U)
#define PORT_GPIO_IP_PIN_OUT_ON  (1U)

/* Port pin output data selection.  */
#define PORT_GPIO_IP_PIN_OUT_LOW  (0U)
#define PORT_GPIO_IP_PIN_OUT_HIGH (1U)

/* PORT_PinOutType_Sel PORT Pin Output Type Selection.  */
#define PORT_GPIO_IP_PIN_OUT_TYPE_PP  (0U)
#define PORT_GPIO_IP_PIN_OUT_TYPE_OD  (1U)

/* Port pin internal pull-up and pull-down resistor selection.  */
#define PORT_GPIO_IP_PIN_PULL_OFF  (0U)
#define PORT_GPIO_IP_PIN_PULLUP_ON (1U)
#define PORT_GPIO_IP_PIN_PULLDN_ON (2U)

/* Port pin output speed.  */
#define PORT_GPIO_IP_PIN_OUT_SPEED_LOW    (0U)
#define PORT_GPIO_IP_PIN_OUT_SPEED_MEDIUM (1U)
#define PORT_GPIO_IP_PIN_OUT_SPEED_FAST   (2U)
#define PORT_GPIO_IP_PIN_OUT_SPEED_HIGH   (3U)

/* Port pin input enable selection  */
#define PORT_GPIO_IP_PIN_IN_OFF (0U)
#define PORT_GPIO_IP_PIN_IN_ON  (1U)

/* Port pin output latch.  */
#define PORT_GPIO_IP_PIN_LATCH_OFF (0U)
#define PORT_GPIO_IP_PIN_LATCH_ON  (1U)

/* Port pin type selection.  */
#define PORT_GPIO_IP_PIN_ATTR_DIGITAL (0U)
#define PORT_GPIO_IP_PIN_ATTR_ANALOG  (1U)


/* Port pin External falling rising.  */
#define PORT_GPIO_IP_PIN_IT_OFF (0U)
#define PORT_GPIO_IP_PIN_IT_FT  (1U)
#define PORT_GPIO_IP_PIN_IT_RT  (2U)
#define PORT_GPIO_IP_PIN_IT_RFT (3U)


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
/*  Export IPC configurations.  */
PORT_IP_CONFIG_EXT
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




/*------------------------------------------------------------------------------------------------|
| Module ID   | PORT_MODULE_ID (124)                                                              |
| Service ID  | PORT_REFRESH_PORT_DIRECTION_ID (0x02)                                             |
| Name        | Port_RefreshPortDirection                                                         |
| Contents    | The module shall refresh the direction of all configured ports according to their |
|             | configured directions.                                                            |
| SRS ID      | [SWS_Port_00142]                                                                  |
| Author      | HaoNP                                                                             |
| Param [in]  | None                                                                              |
| Param [out] | None                                                                              |
| Return      | None                                                                              |
| SWS ID:     | SWS_Port_00060, SWS_Port_00061, SWS_Port_00066, SWS_Port_00077,SWS_Port_00087,    |
|             | SWS_Port_00142, SWS_Port_00146                                                    |
| Vender ID   | --                                                                                |
| Sync/Async  | Synchronous                                                                       |
|------------------------------------------------------------------------------------------------*/
/**
 *  @brief          Initializes the Port Driver module.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_00101,PORT_GPIO_IP_00102,PORT_GPIO_IP_00103
 *                                     PORT_GPIO_IP_00104,PORT_GPIO_IP_00105,PORT_GPIO_IP_00106
 *                                     PORT_GPIO_IP_00107,PORT_GPIO_IP_00108,PORT_GPIO_IP_00109
 *                                     PORT_GPIO_IP_00110,PORT_GPIO_IP_00111,PORT_GPIO_IP_00112
 *                                     PORT_GPIO_IP_00113,PORT_GPIO_IP_00113,PORT_GPIO_IP_00601
 *                                     PORT_GPIO_IP_00701,PORT_GPIO_IP_00702
 *                  Design ID:         Port_Gpio_Ip_Init_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Port_Gpio_Ip_ConfigType *    
 *  @param[in]      c_para_IpConfig_ptr              Pointer to a Port_Gpio_Ip_ConfigType structure that contains configuration information.
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS    Port driver initialize success                         
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT             Port driver initialized failed                      
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Port_Gpio_Ip_Init(
    const Port_Gpio_Ip_ConfigType *c_para_IpConfig_ptr
);




/*------------------------------------------------------------------------------------------------|
| Module ID   | PORT_MODULE_ID (124)                                                              |
| Service ID  | PORT_REFRESH_PORT_DIRECTION_ID (0x02)                                             |
| Name        | Port_RefreshPortDirection                                                         |
| Contents    | The module shall refresh the direction of all configured ports according to their |
|             | configured directions.                                                            |
| SRS ID      | [SWS_Port_00142]                                                                  |
| Author      | HaoNP                                                                             |
| Param [in]  | None                                                                              |
| Param [out] | None                                                                              |
| Return      | None                                                                              |
| SWS ID:     | SWS_Port_00060, SWS_Port_00061, SWS_Port_00066, SWS_Port_00077,SWS_Port_00087,    |
|             | SWS_Port_00142, SWS_Port_00146                                                    |
| Vender ID   | --                                                                                |
| Sync/Async  | Synchronous                                                                       |
|------------------------------------------------------------------------------------------------*/
/**
 *  @brief          Set the port pin direction.
 *
 *  @details
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_00301,PORT_GPIO_IP_00302,PORT_GPIO_IP_00303
 *                                     PORT_GPIO_IP_00304,PORT_GPIO_IP_00305,PORT_GPIO_IP_00306
 *                                     PORT_GPIO_IP_00307,PORT_GPIO_IP_00601,PORT_GPIO_IP_00702
 *                                     PORT_GPIO_IP_00701
 *                  Design ID:         Port_Gpio_Ip_SetPinDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8  
 *  @param[in]      para_Pin_u8                 Pin index.
 *  @arg            uint8  
 *  @param[in]      IP_Direction           Direction want to change.
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_CONFIG                    Invalid Pin Config Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_DIRECTION         Set Pin Direction Fail cause Expected Direction was wrong
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_DIRECTION_UNCHANGEABLE    Set Pin Direction Fail cause Direction Can't be changed
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT                    Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS           Set Pin Direction Success
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
#if (STD_ON == PORT_GPIO_IP_SET_PIN_DIRECTION_API)
uint8 Port_Gpio_Ip_SetPinDirection( uint8 IP_PinID, uint8 IP_Direction );
#endif /*(STD_ON == PORT_GPIO_IP_SET_PIN_DIRECTION_API)*/





/*------------------------------------------------------------------------------------------------|
| Module ID   | PORT_MODULE_ID (124)                                                              |
| Service ID  | PORT_REFRESH_PORT_DIRECTION_ID (0x02)                                             |
| Name        | Port_RefreshPortDirection                                                         |
| Contents    | The module shall refresh the direction of all configured ports according to their |
|             | configured directions.                                                            |
| SRS ID      | [SWS_Port_00142]                                                                  |
| Author      | HaoNP                                                                             |
| Param [in]  | None                                                                              |
| Param [out] | None                                                                              |
| Return      | None                                                                              |
| SWS ID:     | SWS_Port_00060, SWS_Port_00061, SWS_Port_00066, SWS_Port_00077,SWS_Port_00087,    |
|             | SWS_Port_00142, SWS_Port_00146                                                    |
| Vender ID   | --                                                                                |
| Sync/Async  | Synchronous                                                                       |
|------------------------------------------------------------------------------------------------*/
/**
 *  @brief          Refresh port pin direction.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_00401,PORT_GPIO_IP_00402,PORT_GPIO_IP_00403
 *                                     PORT_GPIO_IP_00404,PORT_GPIO_IP_00601,PORT_GPIO_IP_00701
 *                                     PORT_GPIO_IP_00702
 *                  Design ID:         Port_Gpio_Ip_RefreshPortDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            None
 *  @param[in]      None
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT             Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS    Set Pin Direction Success
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
#if (STD_ON == PORT_GPIO_IP_REFRESH_PORT_DIRECTION_API)
uint8 Port_Gpio_Ip_RefreshPortDirection(void);
#endif /* #if (STD_ON == PORT_GPIO_IP_REFRESH_PORT_DIRECTION_API) */





/*------------------------------------------------------------------------------------------------|
| Module ID   | PORT_MODULE_ID (124)                                                              |
| Service ID  | PORT_REFRESH_PORT_DIRECTION_ID (0x02)                                             |
| Name        | Port_RefreshPortDirection                                                         |
| Contents    | The module shall refresh the direction of all configured ports according to their |
|             | configured directions.                                                            |
| SRS ID      | [SWS_Port_00142]                                                                  |
| Author      | HaoNP                                                                             |
| Param [in]  | None                                                                              |
| Param [out] | None                                                                              |
| Return      | None                                                                              |
| SWS ID:     | SWS_Port_00060, SWS_Port_00061, SWS_Port_00066, SWS_Port_00077,SWS_Port_00087,    |
|             | SWS_Port_00142, SWS_Port_00146                                                    |
| Vender ID   | --                                                                                |
| Sync/Async  | Synchronous                                                                       |
|------------------------------------------------------------------------------------------------*/
/**
 *  @brief          Set Pin Mode for Port Pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_00201,PORT_GPIO_IP_00202,PORT_GPIO_IP_00203
 *                                     PORT_GPIO_IP_00204,PORT_GPIO_IP_00205,PORT_GPIO_IP_00206
 *                                     PORT_GPIO_IP_00207,PORT_GPIO_IP_00208,PORT_GPIO_IP_00601
 *                                     PORT_GPIO_IP_00701,PORT_GPIO_IP_00702
 *                  Design ID:         Port_Gpio_Ip_SetPinMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_PinID      Pin index
 *  @arg            uint32
 *  @param[in]      IP_Mode      Port pin mode
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_CONFIG               Invalid Pin Config Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_MODE         Set Pin Mode Fail cause Expected Mode was wrong
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT               Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_MODE_UNCHANGEABLE    Set Pin Mode Fail cause Mode can't be change
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS      Set Pin Mode Success
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           Driver must be initialized before
 *
 **/
#if (STD_ON == PORT_GPIO_IP_SET_PIN_MODE_API)
uint8 Port_Gpio_Ip_SetPinMode( uint8 IP_PinID, uint32 IP_Mode );
#endif /*(STD_ON == PORT_GPIO_IP_SET_PIN_MODE_API)*/




/*------------------------------------------------------------------------------------------------|
| Module ID   | PORT_MODULE_ID (124)                                                              |
| Service ID  | PORT_REFRESH_PORT_DIRECTION_ID (0x02)                                             |
| Name        | Port_RefreshPortDirection                                                         |
| Contents    | The module shall refresh the direction of all configured ports according to their |
|             | configured directions.                                                            |
| SRS ID      | [SWS_Port_00142]                                                                  |
| Author      | HaoNP                                                                             |
| Param [in]  | None                                                                              |
| Param [out] | None                                                                              |
| Return      | None                                                                              |
| SWS ID:     | SWS_Port_00060, SWS_Port_00061, SWS_Port_00066, SWS_Port_00077,SWS_Port_00087,    |
|             | SWS_Port_00142, SWS_Port_00146                                                    |
| Vender ID   | --                                                                                |
| Sync/Async  | Synchronous                                                                       |
|------------------------------------------------------------------------------------------------*/

/**
 *  @brief          Reset the port pin mode.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_XXXXXX
 *                  Design ID:         Port_Gpio_Ip_ReSetPinMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_PinID                     Port Pin ID number
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_CONFIG               Invalid Pin Config Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_MODE         Set Pin Mode Fail cause Expected Mode was wrong
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT               Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_MODE_UNCHANGEABLE    Set Pin Mode Fail cause Mode can't be change
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS      Set Pin Mode Success 
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
#if (STD_ON == PORT_GPIO_IP_RESET_PIN_MODE_API)
uint8 Port_Gpio_Ip_ReSetPinMode( uint8 IP_PinID );
#endif /*(STD_ON == PORT_GPIO_IP_RESET_PIN_MODE_API)*/


#define STOP_CODE
#include "MemMap.h"



#ifdef __cplusplus
}
#endif

#endif /* PORT_GPIO_IP_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
