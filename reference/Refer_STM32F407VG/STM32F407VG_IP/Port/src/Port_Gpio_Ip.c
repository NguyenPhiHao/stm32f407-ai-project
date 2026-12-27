/*------------------------------------------------------------------------------------------------|
| Project Name| AUTOSAR MCAL                                                                      |
| File Name   | Port_Gpio_Ip.c                                                                    |
| Description:|                                                                                   |
|             | Microcontrollers: STM32F407                                                       |
|             | Compiler        : GCC IAR GHS TASKING                                             |
|             | Technical Ref   : AUTOSAR_SWS_PORTDriver.pdf (4.4.0)                              |
|-------------------------------------------------------------------------------------------------|
| COPYRIGHT                                                                                       |
|-------------------------------------------------------------------------------------------------|
|                                                                                                 |
|                                                                                                 |
|                                                                                                 |
|-------------------------------------------------------------------------------------------------|
| FILE DESCRIPTION                                                                                |
|-------------------------------------------------------------------------------------------------|
| File        | Port_Gpio_Ip.c                                                                    |
| Module      | PORT                                                                              |
| Version     | 1.00.00                                                                           |
| Contents    | PORT Module source                                                                |
|             | The PORT is a basic software module at the service layer of the standardized basic|
|             | software architecture of AUTOSAR.                                                 |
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

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------|
| INCLUDES                                                                                        |
|------------------------------------------------------------------------------------------------*/

#include "Port_Gpio_Ip.h"
#include "Port_Gpio_Ip_VersionInfo.h"
#include "SchM_Port.h"
#include "Common.h"

/*------------------------------------------------------------------------------------------------|
| SOURCE FILE VERSION                                                                             |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| FILE VERSION CHECK                                                                              |
|------------------------------------------------------------------------------------------------*/

#ifndef DISABLE_EXTERNAL_VERSION_CHECK
/**
 * @brief Check if Port_Gpio_Ip.c and Port_Gpio_Ip_Cfg.h are of the same version
 */
#if ((PORT_GPIO_IP_SW_MAJOR_VERSION != PORT_GPIO_IP_CFG_SW_MAJOR_VERSION) || \
     (PORT_GPIO_IP_SW_MINOR_VERSION != PORT_GPIO_IP_CFG_SW_MINOR_VERSION) || \
     (PORT_GPIO_IP_SW_PATCH_VERSION != PORT_GPIO_IP_CFG_SW_PATCH_VERSION))
#error "Inconsistent Software Versions of Port_Gpio_Ip.c and Port_Gpio_Ip_Cfg.h"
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

#define START_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/**
 * @brief  Static pointer to save config set of port driver.
 */
static const Port_Gpio_Ip_ConfigType *s_c_Config_ptr;

#define STOP_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| GLOBAL VARIABLES                                                                                |
|------------------------------------------------------------------------------------------------*/

#define START_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/**
 * @brief  Array save value current Out Function of Pin
 */
static uint32 s_CurrentOutMode[PORT_GPIO_IP_NUM_OF_PIN_CONFIG] = {0};

/**
 * @brief  Array save value current In Function of Pin
 */
static uint32 s_CurrentInMode[PORT_GPIO_IP_NUM_OF_PIN_CONFIG] = {0};

/**
 * @brief  Array save value current Direction of Pin
 */
static uint8 s_CurrentDirection[PORT_GPIO_IP_NUM_OF_PIN_CONFIG] = {0};

#define STOP_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION PROTOTYPES                                                                       |
|------------------------------------------------------------------------------------------------*/

#define START_CODE
#include "MemMap.h"

static uint8 Port_Gpio_Ip_ValidatePinMode(
    uint8 IP_PinID,
    uint32 IP_Mode
);

static uint8 Port_Gpio_Ip_ValidatePinDirection(
    uint8 IP_PinID,
    uint8 IP_Direction
);

static uint8 Port_Gpio_Ip_ValidateDirection(
    uint8 IP_Index
);

static uint8 Port_Gpio_Ip_ValidateMode(
    const Port_Gpio_Ip_PortPinType *c_para_PortPin_ptr,
    uint32 IP_Mode,
    uint8 IP_Index
);

static void Port_Gpio_Ip_SetInMode(
    uint32 IP_Mode,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr,
    uint32 para_PinInModeFunction_u32
);

static void Port_Gpio_Ip_SetOutMode(
    uint32 IP_Mode,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr,
    uint32 para_PinOutModeFunction_u32
);

static void Port_Gpio_Ip_RefreshPinInOut(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_RefreshPinIn(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_RefreshPinOut(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_ChangeDirection(
    uint8 IP_Direction,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_GpiInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_GpoInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static void Port_Gpio_Ip_GpioInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
);

static uint8 Port_Gpio_Ip_CheckListPinInput(
    const Port_Gpio_Ip_PinListType *para_PinList_ptr,
    uint8 para_Pin_u8
);

static uint32 Port_Gpio_Ip_GetAltFunction_By_ListMode(
    const Port_Gpio_Ip_PinInfoType *c_para_ALlModePinInfo_ptr,
    uint32 IP_Mode
);

static uint32 Port_Gpio_Ip_GetAltFunctionByListPinInput(
    const Port_Gpio_Ip_PinListType *para_PinList_ptr,
    uint8 para_Pin_u8
);

#define STOP_CODE
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| LOCAL FUNCTION                                                                                  |
|------------------------------------------------------------------------------------------------*/
#define START_CODE
#include "MemMap.h"

/**
 *  @brief          Validate Port Pin Mode.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_ValidatePinMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_PinID      Port Pin ID
 *  @arg            uint32
 *  @param[in]      IP_Mode      Port Pin Mode
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_CONFIG               Invalid Pin Config Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT               Port Driver haven't been initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_MODE_UNCHANGEABLE    Mode unchangeable error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_MODE         Invalid Mode Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS      No error occurred
 *
 *  @note           None
 *  
 *  @pre            This function is called by Port_Gpio_Ip_SetPinMode.
 *
 *  @post           None
 *
 **/
static uint8 Port_Gpio_Ip_ValidatePinMode(
    uint8 IP_PinID,
    uint32 IP_Mode
)
{
    uint8 l_Index_u8;
    const Port_Gpio_Ip_PinConfigType *l_c_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_c_PortPin_ptr;
    uint8 Return_Value_u8 = PORT_GPIO_IP_CONFIG;

    /* Validate if Driver have initialized before */
    if (NULL_PTR == s_c_Config_ptr)
    {
        /* return PORT_GPIO_IP_UNINIT error */
        Return_Value_u8 = PORT_GPIO_IP_UNINIT;
    }
    else
    {
        for (l_Index_u8 = 0U; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            /* Initialize port config structure */
            l_c_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_c_PortPin_ptr   = l_c_PinConfig_ptr->PortPin_ptr;

            /* Validate if IP_PinID existed in config set */
            if (l_c_PortPin_ptr->GpioNumber_u8 == IP_PinID)
            {
                /* Validate if Pin can change mode */
                if (TRUE == l_c_PortPin_ptr->ModeChangeable_bool)
                {
                    /* Validate pin mode value */
                    Return_Value_u8 = Port_Gpio_Ip_ValidateMode(l_c_PortPin_ptr, IP_Mode, l_Index_u8);
                }
                else
                {
                    Return_Value_u8 = PORT_GPIO_IP_MODE_UNCHANGEABLE;
                }
                break;
            }
        }
    }
    return Return_Value_u8;
}


/**
 *  @brief          Validate Port Pin Mode.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_ValidateMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      c_para_PortPin_ptr      Port Pin struct
 *  @arg            uint32
 *  @param[in]      IP_Mode           Port Pin Mode
 *  @arg            uint8
 *  @param[in]      IP_Index           Index number
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS    Mode parameter is valid
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_MODE       Mode parameter is invalid
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_ValidatePinMode.
 *
 *  @post           None
 *
 **/
static uint8 Port_Gpio_Ip_ValidateMode(
    const Port_Gpio_Ip_PortPinType *c_para_PortPin_ptr,
    uint32 IP_Mode,
    uint8 IP_Index
)
{
    uint8 l_Return_Value_u8  = PORT_GPIO_IP_PROCESS_SUCCESS;
    Port_Gpio_Ip_StatusType l_Status_en = PORT_GPIO_IP_STATUS_DISABLE;
    uint8 l_Index_u8;
    Port_Gpio_Ip_PinListType *l_PinList_ptr;
    const Port_Gpio_Ip_PinInfoType *l_c_PinInfo_ptr;
    const Port_Gpio_Ip_PinConfigType *l_c_PinConfig_ptr;

    l_c_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[IP_Index]);
    l_c_PinInfo_ptr   = &((l_c_PinConfig_ptr->PinInfo_ptr)[IP_Index]);

    /* Check if IP_Mode is existed in range of output mode */
    for (l_Index_u8 = 0U; l_Index_u8 < l_c_PinInfo_ptr->NumberOfMode_u8; l_Index_u8++)
    {
        if (IP_Mode == l_c_PinInfo_ptr->PinMode_ptr[l_Index_u8])
        {
            l_Status_en = PORT_GPIO_IP_STATUS_ENABLE;
        }
    }

    /* Check if IP_Mode is belong to output mode or GPO */
    if ((PORT_GPIO_IP_OUT_MODE_GPO == IP_Mode) || (PORT_GPIO_IP_STATUS_ENABLE == l_Status_en))
    {
        /* Validate if direction support for output mode */
        if (PORT_GPIO_IP_PIN_IN == s_CurrentDirection[IP_Index])
        {
            /* Mode is invalid for input direction */
            l_Return_Value_u8 = PORT_GPIO_IP_INVALID_MODE;
        }
    }
    /* Check if IP_Mode is GPI */
    else if (PORT_GPIO_IP_IN_MODE_GPI == IP_Mode)
    {
        if (PORT_GPIO_IP_PIN_OUT == s_CurrentDirection[IP_Index])
        {
            /* Mode is invalid for output direction */
            l_Return_Value_u8 = PORT_GPIO_IP_INVALID_MODE;
        }
    }
    /* Check if IP_Mode is belong to input mode */
    else if (IP_Mode < PORT_GPIO_IP_MAX_IN_MODE_VALUE)
    {
        l_PinList_ptr = &((s_c_Config_ptr->PinList_ptr)[IP_Mode]);
        l_Return_Value_u8   = PORT_GPIO_IP_INVALID_MODE;

        /* Check if pin is existed in range of pin in input mode */
        if (E_OK == Port_Gpio_Ip_CheckListPinInput(l_PinList_ptr, c_para_PortPin_ptr->PortPinIndex_u8))
        {
            /* Check if direction support input mode */
            if (PORT_GPIO_IP_PIN_IN == s_CurrentDirection[IP_Index])
            {
                l_Return_Value_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;
            }
        }
    }
    else
    {
        l_Return_Value_u8 = PORT_GPIO_IP_INVALID_MODE;
    }

    return l_Return_Value_u8;
}


/**
 *  @brief          Check list of input pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_CheckListPinInput_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Port_Gpio_Ip_PinListType *
 *  @param[in]      para_PinList_ptr      Pin List pointer
 *  @arg            uint8
 *  @param[in]      para_Pin_u8           Port pin index
 *
 *  @return         uint8     
 *  @retval         E_OK                  The Pin in list pin input.
 *  @retval         E_NOT_OK              The Pin not in list pin input.
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_ValidatePinMode.
 *
 *  @post           None
 *
 **/
static uint8 Port_Gpio_Ip_CheckListPinInput(
    const Port_Gpio_Ip_PinListType *para_PinList_ptr,
    uint8 para_Pin_u8
)
{
    uint8 l_PinPos_u8;
    uint8 l_Return_Value_u8 = E_NOT_OK;

    /* For list pin of input mode */
    for (l_PinPos_u8 = 0U; l_PinPos_u8 < para_PinList_ptr->NumberOfPin_u8; l_PinPos_u8++)
    {
        /* If equal to the current pin */
        if (para_Pin_u8 == para_PinList_ptr->PinList_ptr[l_PinPos_u8])
        {
            l_Return_Value_u8 = E_OK;
            break;
        }
    }

    return l_Return_Value_u8;
}

/**
 *  @brief          Get ALT function by list pin input.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_GetAltFunctionByListPinInput_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Port_Gpio_Ip_PinListType *
 *  @param[in]      para_PinList_ptr      Pin List pointer
 *  @arg            uint8
 *  @param[in]      para_Pin_u8           Port pin index
 *
 *  @return         uint32     
 *  @retval         l_ALT_Function_u32    ALT function number
 *
 *  @note           None
 *  
 *  @pre            None.
 *
 *  @post           None
 *
 **/
static uint32 Port_Gpio_Ip_GetAltFunctionByListPinInput(
    const Port_Gpio_Ip_PinListType *para_PinList_ptr,
    uint8 para_Pin_u8
)
{
    uint8 l_PinPos_u8;
    uint32 l_ALT_Function_u32 = E_NOT_OK;

    /* For list pin of input mode */
    for (l_PinPos_u8 = 0U; l_PinPos_u8 < para_PinList_ptr->NumberOfPin_u8; l_PinPos_u8++)
    {
        /* If equal to the current pin */
        if (para_Pin_u8 == para_PinList_ptr->PinList_ptr[l_PinPos_u8])
        {
            l_ALT_Function_u32 = para_PinList_ptr->AltFunction_Number_u32;
            break;
        }
    }

    return l_ALT_Function_u32;
}


/**
 *  @brief          Validate Port Pin Direction.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_ValidatePinDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_PinID      Port Pin Index
 *  @arg            uint8
 *  @param[in]      IP_Direction  Port Pin Direction
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_CONFIG                    Invalid Pin Id Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT                    Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_INVALID_DIRECTION         InValid Direction Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_DIRECTION_UNCHANGEABLE    Direction Unchangeable Error
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS           No Error occurred
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_SetPinDirection.
 *
 *  @post           None
 *
 **/
static uint8 Port_Gpio_Ip_ValidatePinDirection(
    uint8 IP_PinID,
    uint8 IP_Direction
)
{
    uint8 l_Index_u8;
    const Port_Gpio_Ip_PinConfigType *l_c_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_c_PortPin_ptr;
    uint8 l_ReturnValue_u8 = PORT_GPIO_IP_CONFIG;

    /* Validate if Port driver have initialized before */
    if (NULL_PTR == s_c_Config_ptr)
    {
        l_ReturnValue_u8 = PORT_GPIO_IP_UNINIT;
    }
    else if (PORT_GPIO_IP_PIN_INOUT < IP_Direction)
    {
        l_ReturnValue_u8 = PORT_GPIO_IP_INVALID_DIRECTION;
    }
    else
    {
        for (l_Index_u8 = 0U; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            l_c_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_c_PortPin_ptr   = (l_c_PinConfig_ptr->PortPin_ptr);

            /* Validate if IP_PinID exist in config set */
            if (IP_PinID == l_c_PortPin_ptr->GpioNumber_u8)
            {
                /* Validate if Pin can change direction */
                if (TRUE == l_c_PortPin_ptr->DirectionChangeable_bool)
                {
                    /* Validate port pin direction */
                    l_ReturnValue_u8 = Port_Gpio_Ip_ValidateDirection(l_Index_u8);
                }
                else
                {
                    l_ReturnValue_u8 = PORT_GPIO_IP_DIRECTION_UNCHANGEABLE;
                }
                break;
            }
        }
    }

    return l_ReturnValue_u8;
}

/**
 *  @brief          Validate Port Pin Direction.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_ValidateDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index      Index number
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS           No Error occurred
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_DIRECTION_UNCHANGEABLE    Direction unchangeable Error
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_ValidatePinDirection.
 *
 *  @post           None
 *
 **/
static uint8 Port_Gpio_Ip_ValidateDirection(
    uint8 IP_Index
)
{
    uint8 l_ReturnValue_u8 = PORT_GPIO_IP_DIRECTION_UNCHANGEABLE;

    /* Validate that pin have enough condition to change direction */
    switch (s_CurrentDirection[IP_Index])
    {
        /* Current direction of pin is output */
        case PORT_GPIO_IP_PIN_OUT:
            /* Current mode is GPO */
            if (PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index])
            {
                l_ReturnValue_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;
            }
            break;
        /* Current direction of pin is Input */
        case PORT_GPIO_IP_PIN_IN:
            /* Current mode is GPI */
            if (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index])
            {
                l_ReturnValue_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;
            }
            break;
        /* Current direction of pin is in-output */
        case PORT_GPIO_IP_PIN_INOUT:
            /* Check if current mode is GPIO */
            if ((PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index]) && (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index]))
            {
                l_ReturnValue_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;
            }
            break;
        default:
            (void)0;
            break;
    }
    return l_ReturnValue_u8;
}


/**
 *  @brief          Set Mode for Pin have Direction is Input.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_SetInMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32
 *  @param[in]      IP_Mode                      New Port Pin mode to be set on port pin
 *  @arg            uint8
 *  @param[in]      IP_Index                      Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                   Variable structure that contains configuration information
 *  @arg            uint32
 *  @param[in]      para_PinInModeFunction_u32         Pin of input mode function
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_SetPinMode.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_SetInMode(
    uint32 IP_Mode,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr,
    uint32 para_PinInModeFunction_u32
)
{
   Port_Gpio_Ip_PinListType *l_PinList_ptr;
   uint32 AltFunction_Number_u32 = PORT_FUNC_ALT0;

    /* Input but is different GPI, Clear ALT function current */
    if (PORT_GPIO_IP_IN_MODE_GPI != s_CurrentInMode[IP_Index])
    {
        l_PinList_ptr  = &((s_c_Config_ptr->PinList_ptr)[s_CurrentInMode[IP_Index]]);

        if((uint8)E_OK == Port_Gpio_Ip_CheckListPinInput(l_PinList_ptr,para_PortPin_ptr->PortPinIndex_u8))
        {
            /* Get old ALT function */
            AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunctionByListPinInput(l_PinList_ptr, para_PortPin_ptr->PortPinIndex_u8);
            /* Clear ALT function current */
            Port_Hw_ClearAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);
        }
    }

    /* Set new input mode for pin, Not GPI => ALT Function Mode */
    if (PORT_GPIO_IP_IN_MODE_GPI != IP_Mode)
    {
        l_PinList_ptr  = &((s_c_Config_ptr->PinList_ptr)[IP_Mode]);

        if((uint8)E_OK == Port_Gpio_Ip_CheckListPinInput(l_PinList_ptr,para_PortPin_ptr->PortPinIndex_u8))
        {
            /* Get new ALT function */
            AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunctionByListPinInput(l_PinList_ptr, para_PortPin_ptr->PortPinIndex_u8);
            /* Clear ALT function current */
            Port_Hw_SettingAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);
        }

        /* Enable ALT direction for pin */
        Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_DisableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    else
    {
        /* Mode is IN_MODE_GPI */
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }

    
    /* Save current input mode to Current InMode array */
    s_CurrentInMode[IP_Index] = IP_Mode;
}

/**
 *  @brief          Set Mode for Pin have Direction is Output.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_SetOutMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32
 *  @param[in]      IP_Mode                      New Port Pin mode to be set on port pin
 *  @arg            uint8
 *  @param[in]      IP_Index                      Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                   Variable structure that contains configuration information
 *  @arg            uint32
 *  @param[in]      para_PinOutModeFunction_u32        Pin of output mode function
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_SetPinMode.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_SetOutMode(
    uint32 IP_Mode,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr,
    uint32 para_PinOutModeFunction_u32
)
{
    const Port_Gpio_Ip_PinInfoType *l_PinInfo_ptr;
    const Port_Gpio_Ip_PinInfoType *l_AllModePinInfo_ptr;
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;
    uint32 AltFunction_Number_u32 = PORT_FUNC_ALT0;

    l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[IP_Index]);
    l_PinInfo_ptr   = &((l_PinConfig_ptr->PinInfo_ptr)[IP_Index]);
    l_AllModePinInfo_ptr   = &((l_PinConfig_ptr->AllModePinInfo_ptr)[IP_Index]);

    /* Output but is different GPO, Clear ALT function current */
    /* Đang là 1 ALT function khác thì xóa thằng đó đi */
    if (PORT_GPIO_IP_OUT_MODE_GPO != s_CurrentOutMode[IP_Index])
    {
        /* Get ALT function by ListMode */
        AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunction_By_ListMode(l_AllModePinInfo_ptr, s_CurrentOutMode[IP_Index]);
        /* Clear ALT function */
        Port_Hw_ClearAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);
    }

    /* Set new out mode for pin */
    if (PORT_GPIO_IP_OUT_MODE_GPO != IP_Mode)
    {
        /* Get ALT function by ListMode */
        AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunction_By_ListMode(l_AllModePinInfo_ptr, IP_Mode);
        /* Set ALT function */
        Port_Hw_SettingAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);

        /* Enable ALT direction for pin */
        Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_DisableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    else
    {
        /* Mode is OUT_MODE_GPO */
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    
    
    /* Save current input mode to Current OutMode array */
    s_CurrentOutMode[IP_Index] = IP_Mode;

}


/**
 *  @brief          Refresh Pin Direction to Initial Direction is In-Output.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_RefreshPinInOut_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index                         Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                      Variable structure that contains port pin information
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_RefreshPortDirection.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_RefreshPinInOut(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    if ((PORT_GPIO_IP_PIN_IN == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index]))
    {
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        s_CurrentOutMode[IP_Index]   = PORT_GPIO_IP_OUT_MODE_GPO;
        s_CurrentDirection[IP_Index] = PORT_GPIO_IP_PIN_INOUT;
    }
    else if ((PORT_GPIO_IP_PIN_OUT == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index]))
    {
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        s_CurrentInMode[IP_Index]    = PORT_GPIO_IP_IN_MODE_GPI;
        s_CurrentDirection[IP_Index] = PORT_GPIO_IP_PIN_INOUT;
    }
}


/**
 *  @brief          Refresh Pin Direction to Initial Direction is Input.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_RefreshPinIn_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index                         Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                      Variable structure that contains port pin information
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_RefreshPortDirection.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_RefreshPinIn(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    if ((PORT_GPIO_IP_PIN_INOUT == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index]) && (PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index]))
    {
        Port_Hw_DisableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        s_CurrentDirection[IP_Index] = (uint8)PORT_GPIO_IP_PIN_IN;
    }
    else if ((PORT_GPIO_IP_PIN_OUT == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index]))
    {
        Port_Hw_DisableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        s_CurrentInMode[IP_Index] = (uint32)PORT_GPIO_IP_IN_MODE_GPI;
        s_CurrentDirection[IP_Index] = (uint8)PORT_GPIO_IP_PIN_IN;
    }
}


/**
 *  @brief          Refresh Pin Direction to Initial Direction is Output.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_RefreshPinOut_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index                         Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                      Variable structure that contains port pin information
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_RefreshPortDirection.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_RefreshPinOut(
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    if ((PORT_GPIO_IP_PIN_INOUT == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index]) && (PORT_GPIO_IP_OUT_MODE_GPO == s_CurrentOutMode[IP_Index]))
    {
        /* Both In-Out, must to disable In */
        Port_Hw_DisableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Save current direction to static array */
        s_CurrentDirection[IP_Index] = PORT_GPIO_IP_PIN_OUT;
    }
    else if ((PORT_GPIO_IP_PIN_IN == s_CurrentDirection[IP_Index]) && (PORT_GPIO_IP_IN_MODE_GPI == s_CurrentInMode[IP_Index]))
    {
        Port_Hw_DisableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Save current direction to static array */
        s_CurrentOutMode[IP_Index]   = PORT_GPIO_IP_OUT_MODE_GPO;
        s_CurrentDirection[IP_Index] = PORT_GPIO_IP_PIN_OUT;
    }
}


/**
 *  @brief          Change Direction for Specific Pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         static void Port_Gpio_Ip_ChangeDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Direction                    Port Pin Direction
 *  @arg            uint8
 *  @param[in]      IP_Index                        Port Pin Index
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                     Variable structure that contains port pin information.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           This function will be called by Port_Gpio_Ip_SetPinDirection
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_ChangeDirection(
    uint8 IP_Direction,
    uint8 IP_Index,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    if (PORT_GPIO_IP_PIN_IN == IP_Direction)
    {
        /* Change direction to input */
        Port_Hw_DisableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Change mode to GPI */
        s_CurrentInMode[IP_Index]    = PORT_GPIO_IP_IN_MODE_GPI;

        /* Save Current direction */
        s_CurrentDirection[IP_Index] = IP_Direction;
    }
    else if (PORT_GPIO_IP_PIN_OUT == IP_Direction)
    {
        /* Change direction to output */
        Port_Hw_DisableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Change mode to GPO */
        s_CurrentOutMode[IP_Index]   = PORT_GPIO_IP_OUT_MODE_GPO;

        /* Save Current direction */
        s_CurrentDirection[IP_Index] = IP_Direction;
    }
    else if (PORT_GPIO_IP_PIN_INOUT == IP_Direction)
    {
        /* Change Direction to in-output */
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Change mode to GPO and GPI */
        s_CurrentOutMode[IP_Index]   = PORT_GPIO_IP_OUT_MODE_GPO;
        s_CurrentInMode[IP_Index]    = PORT_GPIO_IP_IN_MODE_GPI;

        /* Save Current direction */
        s_CurrentDirection[IP_Index] = IP_Direction;
    }
}

/**
 *  @brief          Get ALT function by find in List Mode.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_GetAltFunction_By_ListMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Port_Gpio_Ip_PinInfoType *
 *  @param[in]      c_para_ALlModePinInfo_ptr      All mode of Pin Info pointer
 *  @arg            uint32
 *  @param[in]      IP_Mode                 Port pin mode
 *
 *  @return         uint32     
 *  @retval         l_ALT_Function_u32    ALT function number.
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static uint32 Port_Gpio_Ip_GetAltFunction_By_ListMode(
    const Port_Gpio_Ip_PinInfoType *c_para_ALlModePinInfo_ptr,
    uint32 IP_Mode
)
{
    uint8 l_ModePos_u8;
    uint32 l_ALT_Function_u32 = PORT_FUNC_ALT0;

    for (l_ModePos_u8 = 0U; l_ModePos_u8 < c_para_ALlModePinInfo_ptr->NumberOfMode_u8; l_ModePos_u8++)
    {
        /* Check mode in List array of output mode for each pin */
        if (IP_Mode == c_para_ALlModePinInfo_ptr->PinMode_ptr[l_ModePos_u8])
        {
            l_ALT_Function_u32 = (uint32)l_ModePos_u8;
            break;
        }
    }
    return l_ALT_Function_u32;
}


/**
 *  @brief          Initialize Gpi for Pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_GpiInit_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index      Port Pin Index
 *  @arg            const Port_Gpio_Ip_PinSettingType *
 *  @param[in]      para_PinSetting_ptr                     Variable structure that contains pin setting information.
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                        Variable structure that contains port pin information.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_Init.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_GpiInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    Port_Gpio_Ip_PinListType *l_PinList_ptr;
    const Port_Gpio_Ip_PinInfoType *l_PinInfo_ptr;
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;

    l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[IP_Index]);
    l_PinInfo_ptr   = &((l_PinConfig_ptr->PinInfo_ptr)[IP_Index]);
    l_PinList_ptr   = &((s_c_Config_ptr->PinList_ptr)[para_PinSetting_ptr->InFuncSel_u32]);
    uint32 AltFunction_Number_u32 = PORT_FUNC_ALT0;

    /* Set INPUT mà không phải là GPI thì là ALT function */
    if (PORT_GPIO_IP_IN_MODE_GPI != para_PinSetting_ptr->InFuncSel_u32)
    {
        /* Check ALT function output in ListMode */
        if(E_OK == Port_Gpio_Ip_CheckListPinInput(l_PinList_ptr, para_PortPin_ptr->PortPinIndex_u8))
        {
            AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunctionByListPinInput(l_PinList_ptr, para_PortPin_ptr->PortPinIndex_u8);
            /* Config ALT function */
            Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
            Port_Hw_SettingAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);

            /* Set ALT direction */
            Port_Hw_DisableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
            Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        }
    }
    else
    {
        /* Set Input direction */
        Port_Hw_EnableInputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Clear ALT function */
        Port_Hw_ClearAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);

        /* External Interrupt for input direction */
        if(PORT_GPIO_IP_PIN_IT_OFF != para_PortPin_ptr->ExternalInterrupt_u8)
        {
            Port_Hw_Setting_ExternalInterrupt(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16,para_PortPin_ptr->ExternalInterrupt_u8);
        }
    }

    /* Configure the speed */
    Port_Hw_SettingSpeed(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->PortPinSpeed_u32);

    /* Configure the PUPD */
    Port_Hw_SettingPUPD(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->PullType_u32);

    /* Configure the optype */
    Port_Hw_SettingOpenType(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->OpenDrain_u32);

    /* Check if user want to enable latch */
    if (PORT_GPIO_IP_PIN_LATCH_ON == para_PinSetting_ptr->OutLatchEn_u32)
    {
        /* The value of this port bit can no longer be modified until the next MCU or peripheral reset. */
        Port_Hw_EnableLatch(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    else
    {
        Port_Hw_DisableLatch(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }

    /* Save Current input mode to static array */
    s_CurrentInMode[IP_Index] = para_PinSetting_ptr->InFuncSel_u32;
}


/**
 *  @brief          Initialize Gpo for Pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_GpoInit_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index      Port Pin Index
 *  @arg            const Port_Gpio_Ip_PinSettingType *
 *  @param[in]      para_PinSetting_ptr                     Variable structure that contains pin setting information.
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                        Variable structure that contains port pin information.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_Init.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_GpoInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    Port_Gpio_Ip_PinListType *l_PinList_ptr;
    const Port_Gpio_Ip_PinInfoType *l_PinInfo_ptr;
    const Port_Gpio_Ip_PinInfoType *l_AllModePinInfo_ptr;
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;

    l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[IP_Index]);
    l_PinInfo_ptr   = &((l_PinConfig_ptr->PinInfo_ptr)[IP_Index]);
    l_AllModePinInfo_ptr   = &((l_PinConfig_ptr->AllModePinInfo_ptr)[IP_Index]);
    l_PinList_ptr   = &((s_c_Config_ptr->PinList_ptr)[para_PinSetting_ptr->InFuncSel_u32]);
    uint32 AltFunction_Number_u32 = PORT_FUNC_ALT0;

    /* Cần set OUTPUT nhưng không phải GPO thì là ALT function */
    if (PORT_GPIO_IP_OUT_MODE_GPO != para_PinSetting_ptr->OutFuncSel_u32)
    {
        /* Get ALT function by ListMode */
        AltFunction_Number_u32 = Port_Gpio_Ip_GetAltFunction_By_ListMode(l_AllModePinInfo_ptr, para_PinSetting_ptr->OutFuncSel_u32);
        /* Config ALT function */
        Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_SettingAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);

        /* Set ALT direction */
        Port_Hw_DisableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
        Port_Hw_EnableALTFunctionDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    else
    {
        /* Set Output direction */
        Port_Hw_EnableOutputDir(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);

        /* Clear ALT function */
        Port_Hw_ClearAltFunction(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, AltFunction_Number_u32);
    }

    /* Configure the speed */
    Port_Hw_SettingSpeed(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->PortPinSpeed_u32);

    /* Configure the PUPD */
    Port_Hw_SettingPUPD(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->PullType_u32);

    /* Configure the optype */
    Port_Hw_SettingOpenType(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16, para_PinSetting_ptr->OpenDrain_u32);

    /* Check if enable latch */
    if (PORT_GPIO_IP_PIN_LATCH_ON == para_PinSetting_ptr->OutLatchEn_u32)
    {
        /* The value of this port bit can no longer be modified until the next MCU or peripheral reset. */
        Port_Hw_EnableLatch(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }
    else
    {
        Port_Hw_DisableLatch(para_PortPin_ptr->Port_u8, para_PortPin_ptr->Pin_u16);
    }

    /* Save current output mode to static array */
    s_CurrentOutMode[IP_Index] = para_PinSetting_ptr->OutFuncSel_u32;
}


/**
 *  @brief          Initialize Gpio for Pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Port_Gpio_Ip_GpioInit_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8
 *  @param[in]      IP_Index      Port Pin Index
 *  @arg            const Port_Gpio_Ip_PinSettingType *
 *  @param[in]      para_PinSetting_ptr                     Variable structure that contains pin setting information.
 *  @arg            const Port_Gpio_Ip_PortPinType *
 *  @param[in]      para_PortPin_ptr                        Variable structure that contains port pin information.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *  
 *  @pre            This function will be called by Port_Gpio_Ip_Init.
 *
 *  @post           None
 *
 **/
static void Port_Gpio_Ip_GpioInit(
    uint8 IP_Index,
    const Port_Gpio_Ip_PinSettingType *para_PinSetting_ptr,
    const Port_Gpio_Ip_PortPinType *para_PortPin_ptr
)
{
    /* Chip is not support this feature */
    (void)IP_Index;
    (void)para_PinSetting_ptr;
    (void)para_PortPin_ptr;

}

#define STOP_CODE
#include "MemMap.h"

/*------------------------------------------------------------------------------------------------|
| GLOBAL FUNCTION                                                                                 |
|------------------------------------------------------------------------------------------------*/
#define START_CODE
#include "MemMap.h"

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
)
{
    uint8 l_Index_u8;
    uint8 l_Result_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;
    const Port_Gpio_Ip_PinConfigType *l_c_PinConfig_ptr;
    const Port_Gpio_Ip_PinSettingType *l_c_PinSetting_ptr;
    const Port_Gpio_Ip_PortPinType *l_c_PortPin_ptr;
    const Port_Gpio_Ip_ConfigType *l_c_LocalConfig_ptr = c_para_IpConfig_ptr;

    PORT_IP_DEV_ASSERT(NULL_PTR != l_c_LocalConfig_ptr);

    if (NULL_PTR == l_c_LocalConfig_ptr)
    {
        l_Result_u8 = PORT_GPIO_IP_UNINIT;
    }
    else
    {
        /* Save port config data to static pointer */
        s_c_Config_ptr = l_c_LocalConfig_ptr;

        for(l_Index_u8 = 0U; l_Index_u8 < l_c_LocalConfig_ptr->NumPins_u8; l_Index_u8++)
        {
            /* Initialize of pin config structure */
            l_c_PinConfig_ptr  = &((l_c_LocalConfig_ptr->PinConfig_ptr)[l_Index_u8]);
            l_c_PinSetting_ptr = (l_c_PinConfig_ptr->PinSetting_ptr);
            l_c_PortPin_ptr    = (l_c_PinConfig_ptr->PortPin_ptr);

            Port_Hw_ControlPeripheralClock(l_c_PortPin_ptr->Port_u8, ENABLE);

            /* Check if debug mode of Pin is enable */
            if ((uint8)PORT_GPIO_IP_STATUS_ENABLE == l_c_PortPin_ptr->DebugPort_u8)
            {
                /* Do something (PA13 PA14 PA15 PB3 PB4) */
            }
            /* If pin attribute is analog */
            else if (PORT_GPIO_IP_PIN_ATTR_ANALOG == l_c_PinSetting_ptr->PinAttr_u32)
            {
                Port_Hw_EnableAnalog(l_c_PortPin_ptr->Port_u8, l_c_PortPin_ptr->Pin_u16);
            }
            else
            {
                switch (l_c_PortPin_ptr->Direction_u8)
                {
                    case PORT_GPIO_IP_PIN_INOUT:
                        Port_Gpio_Ip_GpioInit(l_Index_u8, l_c_PinSetting_ptr, l_c_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_c_PortPin_ptr->Direction_u8;
                        break;
                    case PORT_GPIO_IP_PIN_OUT:
                        Port_Gpio_Ip_GpoInit(l_Index_u8, l_c_PinSetting_ptr, l_c_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_c_PortPin_ptr->Direction_u8;
                        break;
                    case PORT_GPIO_IP_PIN_IN:
                        Port_Gpio_Ip_GpiInit(l_Index_u8, l_c_PinSetting_ptr, l_c_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_c_PortPin_ptr->Direction_u8;
                        break;
                    default:
                        l_Result_u8 = PORT_GPIO_IP_UNINIT;
                        break;
                }
            }
        }

        /* Initialize all unused pin */
        for(l_Index_u8 = 0; l_Index_u8 < l_c_LocalConfig_ptr->NumUnusedPin_u8; l_Index_u8++)
        {
            Port_Hw_InitUnusedPin(l_c_LocalConfig_ptr->UnUsedPinConfig_ptr[l_Index_u8].Port_u8, l_c_LocalConfig_ptr->UnUsedPinConfig_ptr[l_Index_u8].Pin_u16);
        }

    }

    return l_Result_u8;
}

#if (STD_ON == PORT_GPIO_IP_SET_PIN_DIRECTION_API)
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
 *                  Reentrancy:        Reentrant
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
 *  @pre            Driver must be initialized before
 *
 *  @post           None
 *
 **/
uint8 Port_Gpio_Ip_SetPinDirection(
    uint8 IP_PinID,
    uint8 IP_Direction
)
{
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_PortPin_ptr;
    uint8 l_Index_u8;
    uint8 l_Result_u8;

    PORT_IP_DEV_ASSERT(NULL_PTR != s_c_Config_ptr);
    PORT_IP_DEV_ASSERT((boolean)(PORT_GPIO_IP_NUM_OF_PIN_CONFIG > IP_PinID));
    PORT_IP_DEV_ASSERT((boolean)(0U != IP_PinID));

    /* Only change when Dir=OUT and Mode=GPO */
    /* Only change when Dir=IN and Mode=GPI */
    l_Result_u8 = Port_Gpio_Ip_ValidatePinDirection(IP_PinID, IP_Direction);
    PORT_IP_DEV_ASSERT(PORT_GPIO_IP_INVALID_DIRECTION != l_Result_u8);

    if (PORT_GPIO_IP_PROCESS_SUCCESS == l_Result_u8)
    {
        SchM_Enter_Port_PORT_EXCLUSIVE_AREA_00();

        for (l_Index_u8 = 0U; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_PortPin_ptr   = (l_PinConfig_ptr->PortPin_ptr);

            /* Check Pin have existed in configSet */
            if (IP_PinID == l_PortPin_ptr->GpioNumber_u8)
            {
                /* Change to new direction */
                Port_Gpio_Ip_ChangeDirection(IP_Direction, l_Index_u8, l_PortPin_ptr);
                break;
            }
        }

        SchM_Exit_Port_PORT_EXCLUSIVE_AREA_00();
    }

    return l_Result_u8;
}
#endif /*(STD_ON == PORT_GPIO_IP_SET_PIN_DIRECTION_API)*/

/**
 *  @brief          Refresh port direction.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_00401,PORT_GPIO_IP_00402,PORT_GPIO_IP_00403
 *                                     PORT_GPIO_IP_00404,PORT_GPIO_IP_00601,PORT_GPIO_IP_00701
 *                                     PORT_GPIO_IP_00702
 *                  Design ID:         Port_Gpio_Ip_RefreshPortDirection_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            None
 *  @param[in]      None
 *
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_UNINIT             Port Driver haven't initialized before
 *  @return         uint8     
 *  @retval         PORT_GPIO_IP_PROCESS_SUCCESS    Refresh Pin Direction Success
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Port_Gpio_Ip_RefreshPortDirection(
    void
)
{
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_PortPin_ptr;
    uint8 l_Index_u8;
    uint8 l_Result_u8 = PORT_GPIO_IP_PROCESS_SUCCESS;

    PORT_IP_DEV_ASSERT(NULL_PTR != s_c_Config_ptr);

    SchM_Enter_Port_PORT_EXCLUSIVE_AREA_02();

    if (NULL_PTR == s_c_Config_ptr)
    {
        l_Result_u8 = PORT_GPIO_IP_UNINIT;
    }
    else
    {
        for (l_Index_u8 = 0U; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            /* Parameter of Pin config structure */
            l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_PortPin_ptr   = (l_PinConfig_ptr->PortPin_ptr);

            /* Check if current pin can change direction */
            if (TRUE == l_PortPin_ptr->DirectionChangeable_bool)
            {
                /* Refresh direction to initial direction of them in config set */
                switch (l_PortPin_ptr->Direction_u8)
                {
                    case PORT_GPIO_IP_PIN_INOUT:
                        /* Refresh direction to in-out */
                        Port_Gpio_Ip_RefreshPinInOut(l_Index_u8, l_PortPin_ptr);
                        break;
                    case PORT_GPIO_IP_PIN_OUT:
                        /* Refresh direction to output */
                        Port_Gpio_Ip_RefreshPinOut(l_Index_u8, l_PortPin_ptr);
                        break;
                    case PORT_GPIO_IP_PIN_IN:
                        /* Refresh direction to input */
                        Port_Gpio_Ip_RefreshPinIn(l_Index_u8, l_PortPin_ptr);
                        break;
                    default:
                        (void)0;
                        break;
                }
            }
        }
    }

    SchM_Exit_Port_PORT_EXCLUSIVE_AREA_02();

    return l_Result_u8;
}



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
uint8 Port_Gpio_Ip_SetPinMode(
    uint8 IP_PinID,
    uint32 IP_Mode
)
{
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_PortPin_ptr;
    const Port_Gpio_Ip_PinSettingType *l_PinSetting_ptr;
    uint8 l_Index_u8;
    uint8 l_Result_u8;

    PORT_IP_DEV_ASSERT(NULL_PTR != s_c_Config_ptr);
    PORT_IP_DEV_ASSERT((boolean)(PORT_GPIO_IP_NUM_OF_PIN_CONFIG > IP_PinID));
    PORT_IP_DEV_ASSERT((boolean)(0U != IP_PinID));

    /* Validate input parameter */
    l_Result_u8 = Port_Gpio_Ip_ValidatePinMode(IP_PinID, IP_Mode);
    PORT_IP_DEV_ASSERT(PORT_GPIO_IP_INVALID_MODE != l_Result_u8);

    if (PORT_GPIO_IP_PROCESS_SUCCESS == l_Result_u8)
    {
        SchM_Enter_Port_PORT_EXCLUSIVE_AREA_01();

        for (l_Index_u8 = 0; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_PortPin_ptr   = (l_PinConfig_ptr->PortPin_ptr);
            l_PinSetting_ptr = (l_PinConfig_ptr->PinSetting_ptr);

            Port_Hw_EnableLatch(l_PortPin_ptr->Port_u8, l_PortPin_ptr->Pin_u16);

            /* Check to detect pin will be set mode */
            if (IP_PinID == l_PortPin_ptr->GpioNumber_u8)
            {
                /* Set new mode to Pin depend on their current direction */
                if (PORT_GPIO_IP_PIN_IN == s_CurrentDirection[l_Index_u8])
                {
                    Port_Gpio_Ip_SetInMode(IP_Mode, l_Index_u8, l_PortPin_ptr, l_PinSetting_ptr->InFuncSel_u32);
                }
                else if (PORT_GPIO_IP_PIN_OUT == s_CurrentDirection[l_Index_u8])
                {
                    Port_Gpio_Ip_SetOutMode(IP_Mode, l_Index_u8, l_PortPin_ptr, l_PinSetting_ptr->OutFuncSel_u32);
                }
                else
                {
                    /* Both In and Out */
                    /* Chip not support this feature */
                }
            }
            else
            {
                /* Do nothing */
            }
            
            Port_Hw_DisableLatch(l_PortPin_ptr->Port_u8, l_PortPin_ptr->Pin_u16);
        }

        SchM_Exit_Port_PORT_EXCLUSIVE_AREA_01();
    }


    return l_Result_u8;
}
#endif /*(STD_ON == PORT_GPIO_IP_SET_PIN_MODE_API)*/





#if (STD_ON == PORT_GPIO_IP_RESET_PIN_MODE_API)
/**
 *  @brief          Reset the port pin mode to port pin mode init.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_GPIO_IP_XXXXXX
 *                  Design ID:         Port_Gpio_Ip_ReSetPinMode_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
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
uint8 Port_Gpio_Ip_ReSetPinMode(
    uint8 IP_PinID
)
{
    const Port_Gpio_Ip_PinConfigType *l_PinConfig_ptr;
    const Port_Gpio_Ip_PortPinType *l_PortPin_ptr;
    const Port_Gpio_Ip_PinSettingType *l_PinSetting_ptr;
    uint8 l_Index_u8;
    uint8 l_Result_u8 = E_OK;

    PORT_IP_DEV_ASSERT((boolean)(PORT_GPIO_IP_NUM_OF_PIN_CONFIG > IP_PinID));
    PORT_IP_DEV_ASSERT((boolean)(0U != IP_PinID));

    SchM_Enter_Port_PORT_EXCLUSIVE_AREA_03();
    if (NULL_PTR == s_c_Config_ptr)
    {
        l_Result_u8 = PORT_GPIO_IP_UNINIT;
    }
    else
    {
        for (l_Index_u8 = 0; l_Index_u8 < s_c_Config_ptr->NumPins_u8; l_Index_u8++)
        {
            l_PinConfig_ptr = &((s_c_Config_ptr->PinConfig_ptr)[l_Index_u8]);
            l_PortPin_ptr   = (l_PinConfig_ptr->PortPin_ptr);
            l_PinSetting_ptr = (l_PinConfig_ptr->PinSetting_ptr);

            /* Check to detect pin will be reset mode */
            if (IP_PinID == l_PortPin_ptr->GpioNumber_u8)
            {
                switch (l_PortPin_ptr->Direction_u8)
                {
                    case PORT_GPIO_IP_PIN_INOUT:
                        Port_Gpio_Ip_GpioInit(l_Index_u8, l_PinSetting_ptr, l_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_PortPin_ptr->Direction_u8;
                        break;
                    case PORT_GPIO_IP_PIN_OUT:
                        Port_Gpio_Ip_GpoInit(l_Index_u8, l_PinSetting_ptr, l_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_PortPin_ptr->Direction_u8;
                        break;
                    case PORT_GPIO_IP_PIN_IN:
                        Port_Gpio_Ip_GpiInit(l_Index_u8, l_PinSetting_ptr, l_PortPin_ptr);
                        s_CurrentDirection[l_Index_u8] = l_PortPin_ptr->Direction_u8;
                        break;
                    default:
                        l_Result_u8 = PORT_GPIO_IP_UNINIT;
                        break;
                }
            }
        }
    }
    SchM_Exit_Port_PORT_EXCLUSIVE_AREA_03();

    return l_Result_u8;
}
#endif /*(STD_ON == PORT_GPIO_IP_RESET_PIN_MODE_API)*/

#define STOP_CODE
#include "MemMap.h"


#ifdef __cplusplus
}
#endif

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
