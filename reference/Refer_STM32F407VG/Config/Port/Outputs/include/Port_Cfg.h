/******************************************************************************/
/* Copyright   :                                                              */
/* System Name : AUTOSAR MCAL                                                 */
/* File Name   : Port_Cfg.h                                                   */
/* Version     : v1.00.00                                                     */
/* Contents    : Port configuration header                                    */
/* Author      : --                                                           */
/* Note        : --                                                           */
/******************************************************************************/
/* Specification of PORT Driver                                               */
/* R22-11                                                                     */
#ifndef PORT_CFG_H_
#define PORT_CFG_H_

/*----------------------------------------------------------------------------*/
/* include headers                                                            */
/*----------------------------------------------------------------------------*/
#include "Std_Types.h"

/*----------------------------------------------------------------------------*/
/* file version information                                                   */
/*----------------------------------------------------------------------------*/
#define PORT_VENDOR_ID_CFG_H                   ( 0X0FU )
#define PORT_MODULE_ID_CFG_H                   ( 0X7FU )

#define PORT_AR_RELEASE_MAJOR_VERSION_CFG_H    ( 0x04U )
#define PORT_AR_RELEASE_MINOR_VERSION_CFG_H    ( 0x04U )
#define PORT_AR_RELEASE_REVISION_VERSION_CFG_H ( 0x04U )

#define PORT_SW_MAJOR_VERSION_CFG_H            ( 0x01U )
#define PORT_SW_MINOR_VERSION_CFG_H            ( 0x00U )
#define PORT_SW_PATCH_VERSION_CFG_H            ( 0x00U )

/*----------------------------------------------------------------------------*/
/* file version checks                                                        */
/*----------------------------------------------------------------------------*/
/* Std_Types.h version check start */
#if ( ( PORT_70_AR_RELEASE_MAJOR_VERSION_CFG_H != STD_TYPES_AR_RELEASE_MAJOR_VERSION ) || \
      ( PORT_70_AR_RELEASE_MINOR_VERSION_CFG_H != STD_TYPES_AR_RELEASE_MINOR_VERSION )   \
    )
  #error "AUTOSAR Version Numbers of Port_70_Cfg.h and Std_Types.h are different"
#endif
/* Std_Types.h version check end */

/*----------------------------------------------------------------------------*/
/* macros                                                                     */
/*----------------------------------------------------------------------------*/

#define PORT_DEV_ERROR_DETECT               ( STD_ON ) /* Switches the Development Error Detection and Notification */
#define PORT_SET_PIN_DIRECTION_API          ( STD_ON ) /* Adds / removes the service Port_SetPinDirection() from the code */
#define PORT_REFRESH_PORT_DIRECTION_API     ( STD_ON ) /* Adds / removes the service Port_RefreshPortDirection() from the code */
#define PORT_VERSION_INFO_API               ( STD_ON ) /* Adds / removes the service Port_VersionInfo() from the code */
#define PORT_SET_PIN_MODE_API               ( STD_ON ) /* Adds / removes the service Port_SetPinMode() from the code */
#define PORT_RESET_PIN_MODE_API             ( STD_ON ) /* [ECUC_Dio_xxxxx] */




#define PORT_MAX_NUMBER                     ( 16U )  /* Max Port Number */
#define PORT_NUM_OF_PORT_CONTAINER          ( 10U )  /* Port Container count */
#define PORT_NUM_PINS                       ( 128U )  /* Port Pin count */
#define PORT_NUM_OF_PIN_CHANGE_MODE         ( 0U  )  /* Port Pin Change mode count */
#define PORT_NUM_OF_CHANGED_MODE            ( 0U  )  /* Change mode count */
#define PORT_NUM_OF_PIOR_SET                ( 8U  )  /* Pin Set count */
#define PORT_NUM_OF_REG_SET                 ( 14U  )  /* Register Set count */
#define PORT_NUM_OF_CONF_MODE               ( 3U  )  /* Configuration Mode count */


#define  PORT_PRECOMPILE_SUPPORT      ( STD_OFF )
#define  PORT_MULTICORE_SUPPORT       ( STD_OFF )
/* Port Mode Select register */
#define PORT_PMSVAL                   ( 0x00U )
/* Port Slew Rate Select register */
#define PORT_PSREVAL                  ( 0x00U )

/* Switch whether to use CC-RL Built-in functions (__clr1, __set1, __not1) */
#define PORT_RL78F2X_FUNCTIONS        ( TRUE )

/*----------------------------------------------------------------------------*/
/* macros                                                                     */
/*----------------------------------------------------------------------------*/
#define PORT_GPIO_PROCESS_SUCCESS           (0x00U)  /* API Port called with no error. */
#define PORT_GPIO_INVALID_MODE              (0x0DU)  /* API Port_Gpio__SetPinMode service called when mode is invalid. */
#define PORT_GPIO_MODE_UNCHANGEABLE         (0x0EU)  /* API Port_Gpio_SetPinMode service called when mode is unchangeable. */
#define PORT_GPIO_DIRECTION_UNCHANGEABLE    (0x0BU)  /* API Port_Gpio_SetPinDirection service called when direction is unchangeable. */
#define PORT_GPIO_CONFIG                    (0x11U)  /* API Port service called when PinId is not existed in config set. */
#define PORT_GPIO_INVALID_DIRECTION         (0x12U)  /* API Port_Gpio_SetPinDirection service called when direction is invalid. */
#define PORT_GPIO_UNINIT                    (0x0FU)  /* API service called when port driver haven't initialized before. */
#endif /* PORT_CFG_H_ */
/* EOF Port_Cfg.h ****************************************************/
