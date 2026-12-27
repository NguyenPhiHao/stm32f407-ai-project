/*------------------------------------------------------------------------------------------------|
| Project Name| AUTOSAR MCAL                                                                      |
| File Name   | Std_Types.h                                                                       |
| Description:|                                                                                   |
|             | Microcontrollers: STM32F407                                                       |
|             | Compiler        : GCC IAR GHS TASKING                                             |
|             | Technical Ref   : Specification of Standard Types.pdf (4.4.0)                     |
|-------------------------------------------------------------------------------------------------|
| COPYRIGHT                                                                                       |
|-------------------------------------------------------------------------------------------------|
|                                                                                                 |
|                                                                                                 |
|                                                                                                 |
|-------------------------------------------------------------------------------------------------|
| FILE DESCRIPTION                                                                                |
|-------------------------------------------------------------------------------------------------|
| File        | Std_Types.h                                                                       |
| Module      | PORT                                                                              |
| Version     | 1.00.00                                                                           |
| Contents    | PORT Module header                                                                |
|             | The PORT is a basic software module at the service layer of the standardized      |
|             | basic software architecture of AUTOSAR.                                           |
|-------------------------------------------------------------------------------------------------|
| AUTHOR IDENTITY                                                                                 |
|-------------------------------------------------------------------------------------------------|
| Author      | HaoNP                                                                             |
| Company     | H-Car Autosar Technology Inc.                                                     |
| Note        | --                                                                                |
|-------------------------------------------------------------------------------------------------|
| REVISION CONTROL HISTORY                                                                        |
|-------------------------------------------------------------------------------------------------|
| V1.00.00 | 01/01/2025 | HaoNP    | [PORT-ID-001] Initial Version.                               |
|                                  |                                                              |
|------------------------------------------------------------------------------------------------*/
#ifndef STD_TYPES_H
#define STD_TYPES_H

#ifdef __cplusplus
extern "C"{
#endif

/*----------------------------------------------------------------------------*/
/* include headers                                                            */
/*----------------------------------------------------------------------------*/
#include "Platform_Types.h"
#include "Compiler.h"

/*----------------------------------------------------------------------------*/
/*  type definitions                                                          */
/*----------------------------------------------------------------------------*/
/* [SWS_Std_00005] */
typedef uint8 Std_ReturnType;

/**
* @brief This type shall be used to request the version of a BSW module using the
*       "ModuleName"_GetVersionInfo() function.
*/
typedef struct
{
    uint16  vendorID;               /* @brief Vendor ID */
    uint16  moduleID;               /* @brief BSW module ID */
    uint8   sw_major_version;       /* @brief BSW module software major version */
    uint8   sw_minor_version;       /* @brief BSW module software minor version */
    uint8   sw_patch_version;       /* @brief BSW module software patch version */
} Std_VersionInfoType;

/*----------------------------------------------------------------------------*/
/* macros                                                                     */
/*----------------------------------------------------------------------------*/
/* [SWS_Std_00006][SWS_Std_00011] */
#define E_OK                    ((Std_ReturnType)0)
#define E_NOT_OK                ((Std_ReturnType)1)

#define E_NO_DTC_AVAILABLE      ((Std_ReturnType)2)
#define E_SESSION_NOT_ALLOWED   ((Std_ReturnType)4)
#define E_PROTOCOL_NOT_ALLOWED  ((Std_ReturnType)5)
#define E_REQUEST_NOT_ACCEPTED  ((Std_ReturnType)8)
#define E_REQUEST_ENV_NOK       ((Std_ReturnType)9)
#define E_PENDING               ((Std_ReturnType)10)
#define E_COMPARE_KEY_FAILED    ((Std_ReturnType)11)
#define E_FORCE_RCRRP           ((Std_ReturnType)12)
#define DCM_E_PENDING          (( Std_ReturnType ) 2u )
#define DCM_E_FORCE_RCRRP      (( Std_ReturnType ) 3u )

/* Det error code for EcuM AlarmClock. */
#define ECUM_E_EARLIER_ACTIVE   (( Std_ReturnType ) 3u )
#define ECUM_E_PAST             (( Std_ReturnType ) 4u )
#define ECUM_E_NOT_ACTIVE       (( Std_ReturnType ) 5u )

/* [SWS_Std_00007] */
#define STD_HIGH                (0x01U)
#define STD_LOW                 (0x00U)

/* [SWS_Std_00013] */
#define STD_ACTIVE              (0x01U)
#define STD_IDLE                (0x00U)

/* [SWS_Std_00010] */
#define STD_ON                  (0x01U)
#define STD_OFF                 (0x00U)

#define STD_UNF                 ((uint8)0x02U)

#ifndef NULL
#define NULL                    (0)
#endif

#ifndef MIN
#define MIN                     (_x,_y) (((_x) < (_y)) ? (_x) : (_y))
#endif
#ifndef MAX
#define MAX                     (_x,_y) (((_x) > (_y)) ? (_x) : (_y))
#endif

/* Interim support for the ECUSAR */
#define STD_TYPES_AR_RELEASE_MAJOR_VERSION      (0x04U)
#define STD_TYPES_AR_RELEASE_MINOR_VERSION      (0x04U)
#define STD_TYPES_AR_RELEASE_REVISION_VERSION   (0x00U)


#ifdef __cplusplus
}
#endif


#endif /* STD_TYPES_H */

/* EOF Std_Types.h ------------------------------------------------------------------------------*/
