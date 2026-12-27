/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 * 
 * File Name: Port_Hw.h
 *
 * Description: Implementation of Port_Hw HW Level layer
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

#ifndef PORT_HW_H
#define PORT_HW_H

#ifdef __cplusplus
extern "C" {
#endif

/*------------------------------------------------------------------------------------------------|
| INCLUDES                                                                                        |
|------------------------------------------------------------------------------------------------*/

#include "STM32F4.h"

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
 * @brief  Port maximum pin number
 */
#define PORT_PIN_NUM_MAX     (16U)


/**
 * @brief  Port pin source value.
 */
#define PORT_PIN_00  (0U)           /* Pin 00 selected   */
#define PORT_PIN_01  (1U)           /* Pin 01 selected   */
#define PORT_PIN_02  (2U)           /* Pin 02 selected   */
#define PORT_PIN_03  (3U)           /* Pin 03 selected   */
#define PORT_PIN_04  (4U)           /* Pin 04 selected   */
#define PORT_PIN_05  (5U)           /* Pin 05 selected   */
#define PORT_PIN_06  (6U)           /* Pin 06 selected   */
#define PORT_PIN_07  (7U)           /* Pin 07 selected   */
#define PORT_PIN_08  (8U)           /* Pin 08 selected   */
#define PORT_PIN_09  (9U)           /* Pin 09 selected   */
#define PORT_PIN_10  (10U)          /* Pin 10 selected   */
#define PORT_PIN_11  (11U)          /* Pin 11 selected   */
#define PORT_PIN_12  (12U)          /* Pin 12 selected   */
#define PORT_PIN_13  (13U)          /* Pin 13 selected   */
#define PORT_PIN_14  (14U)          /* Pin 14 selected   */
#define PORT_PIN_15  (15U)          /* Pin 15 selected   */
#define PORT_PIN_ALL (0xFFFFU)      /* All pins selected */


/**
 * @brief  Port group source value.
 */
#define PORT_GROUP_A (0U) /* Port A selected */
#define PORT_GROUP_B (1U) /* Port B selected */
#define PORT_GROUP_C (2U) /* Port C selected */
#define PORT_GROUP_D (3U) /* Port D selected */
#define PORT_GROUP_E (4U) /* Port E selected */
#define PORT_GROUP_F (5U) /* Port F selected */
#define PORT_GROUP_G (6U) /* Port G selected */
#define PORT_GROUP_H (7U) /* Port H selected */
#define PORT_GROUP_I (8U) /* Port I selected */


/**
 * @brief  Port output mode selection.
 */
#define PORT_FUNC_ALT15     (uint32)(15UL)
#define PORT_FUNC_ALT14     (uint32)(14UL)
#define PORT_FUNC_ALT13     (uint32)(13UL)
#define PORT_FUNC_ALT12     (uint32)(12UL)
#define PORT_FUNC_ALT11     (uint32)(11UL)
#define PORT_FUNC_ALT10     (uint32)(10UL)
#define PORT_FUNC_ALT9      (uint32)(9UL)
#define PORT_FUNC_ALT8      (uint32)(8UL)
#define PORT_FUNC_ALT7      (uint32)(7UL)
#define PORT_FUNC_ALT6      (uint32)(6UL)
#define PORT_FUNC_ALT5      (uint32)(5UL)
#define PORT_FUNC_ALT4      (uint32)(4UL)
#define PORT_FUNC_ALT3      (uint32)(3UL)
#define PORT_FUNC_ALT2      (uint32)(2UL)
#define PORT_FUNC_ALT1      (uint32)(1UL)
#define PORT_FUNC_ALT0      (uint32)(0UL)

#define GPIO_BASEADDR_TO_CODE(x) ((x == GPIOA) ? 0 : (x == GPIOB)     ? 1 \
												   : (x == GPIOC)	  ? 2 \
												   : (x == GPIOD)	  ? 3 \
												   : (x == GPIOE)	  ? 4 \
												   : (x == GPIOF)	  ? 5 \
												   : (x == GPIOG)	  ? 6 \
												   : (x == GPIOH)	  ? 7 \
												   : (x == GPIOI)	  ? 8 \
												   : 0)

#define GET_PORT_BASEADDR(x) ((x == PORT_GROUP_A) ? GPIOA : (x == PORT_GROUP_B)   ? GPIOB \
												   		  : (x == PORT_GROUP_C)	  ? GPIOC \
												   		  : (x == PORT_GROUP_D)	  ? GPIOD \
												   		  : (x == PORT_GROUP_E)	  ? GPIOE \
												   		  : (x == PORT_GROUP_F)	  ? GPIOF \
												   		  : (x == PORT_GROUP_G)	  ? GPIOG \
												   		  : (x == PORT_GROUP_H)	  ? GPIOH \
												   		  : (x == PORT_GROUP_I)	  ? GPIOI \
												   		  : 0)


/**
 * @brief  Port HW pin External falling rising.
 */
#define PORT_GPIO_HW_PIN_IT_OFF (0U)
#define PORT_GPIO_HW_PIN_IT_FT  (1U)
#define PORT_GPIO_HW_PIN_IT_RT  (2U)
#define PORT_GPIO_HW_PIN_IT_RFT (3U)

/*------------------------------------------------------------------------------------------------|
| LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                      |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| EXTERN                                                                                          |
|------------------------------------------------------------------------------------------------*/

 /*-----------------------------------------------------------------------------------------------|
| LOCAL CONSTANTS                                                                                 |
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
 *  @brief          Port Analog Enable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00001
 *                  Design ID:         Port_Hw_EnableAnalog_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline void Port_Hw_EnableAnalog(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
)
{
	uint32 Temp=0;
	uint32 ANALOG_MODE = 0x03U;

	Temp = ANALOG_MODE << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Enable analog mode */
    GET_PORT_BASEADDR(para_Port_u8)->MODER |= Temp;
}


/**
 *  @brief          Port Output Enable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00002
 *                  Design ID:         Port_Hw_EnableOutputDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline void Port_Hw_EnableOutputDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
)
{
	uint32 Temp=0;
	uint32 OUTPUT_MODE = 0x01U;

	Temp = OUTPUT_MODE << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Enable Output mode */
    GET_PORT_BASEADDR(para_Port_u8)->MODER |= Temp;
}


/**
 *  @brief          Port Input Enable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00003
 *                  Design ID:         Port_Hw_EnableInputDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline void Port_Hw_EnableInputDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
)
{
	uint32 Temp=0;
	uint32 INPUT_MODE = 0x00U;

	Temp = INPUT_MODE << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Enable Input mode */
    GET_PORT_BASEADDR(para_Port_u8)->MODER |= Temp;
}

/**
 *  @brief          Port ALT Enable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00003
 *                  Design ID:         Port_Hw_EnableALTFunctionDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline void Port_Hw_EnableALTFunctionDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
)
{
	uint32 Temp=0;
	uint32 ALT_MODE = 0x02U;

	Temp = ALT_MODE << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Enable Input mode */
    GET_PORT_BASEADDR(para_Port_u8)->MODER |= Temp;
}


/**
 *  @brief          Port Input direction Disable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00004
 *                  Design ID:         Port_Hw_DisableInputDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static inline void Port_Hw_DisableInputDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
)
{
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
}


/**
 *  @brief          Setting speed for pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00005
 *                  Design ID:         Port_Hw_SettingSpeed_Activity
 *                  Hardware Register: GPIOx_OSPEEDR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *  @arg            uint32   
 *  @param[in]      para_Speed_u32     Speed Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_SettingSpeed(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint32 para_Speed_u32
);


/**
 *  @brief          Setting PUPD internal resister
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00006
 *                  Design ID:         Port_Hw_SettingPUPD_Activity
 *                  Hardware Register: GPIOx_PUPDR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *  @arg            uint32   
 *  @param[in]      para_PUPD_u32      PUPD resister
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_SettingPUPD(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint32 para_PUPD_u32
);

/**
 *  @brief          Setting Open Drain.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00007
 *                  Design ID:         Port_Hw_SettingOpenType_Activity
 *                  Hardware Register: GPIOx_OTYPER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16            Pin Number
 *  @arg            uint32   
 *  @param[in]      para_OpenDrain_u32      Open Drain/Push Pull
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_SettingOpenType(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint32 para_OpenDrain_u32
);

/**
 *  @brief          Setting External Interrupt Rising Falling.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00008
 *                  Design ID:         Port_Hw_Setting_ExternalInterrupt_Activity
 *                  Hardware Register: EXTI_RTSR, EXTI_FTSR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16            Pin Number
 *  @arg            uint8   
 *  @param[in]      para_RSFL_u8            External Interrupt Rising Falling
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_Setting_ExternalInterrupt(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint8 para_RSFL_u8
);


/**
 *  @brief          Enable Latch.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00009
 *                  Design ID:         Port_Hw_EnableLatch_Activity
 *                  Hardware Register: GPIOx_LCKR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16            Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_EnableLatch(
	uint8 para_Port_u8,
    uint16 para_Pin_u16
);

/**
 *  @brief          Disable Latch.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00010
 *                  Design ID:         Port_Hw_DisableLatch_Activity
 *                  Hardware Register: GPIOx_LCKR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16            Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_DisableLatch(
	uint8 para_Port_u8,
    uint16 para_Pin_u16
);



/**
 *  @brief          Init unused pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00011
 *                  Design ID:         Port_Hw_InitUnusedPin_Activity
 *                  Hardware Register: None
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_InitUnusedPin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);

/**
 *  @brief          Config ALT function.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00012
 *                  Design ID:         Port_Hw_Setting_ExternalInterrupt_Activity
 *                  Hardware Register: GPIOx_AFR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            		 Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16           			 Pin Number
 *  @arg            uint32   
 *  @param[in]      para_AltFunction_Number_u32      ALT function number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_SettingAltFunction(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint32 para_AltFunction_Number_u32
);


/**
 *  @brief          Enable clock for peripheral.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00013
 *                  Design ID:         Port_Hw_ControlPeripheralClock_Activity
 *                  Hardware Register: RCC->AHB1ENR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8            		 Port Number
 *  @arg            uint8   
 *  @param[in]      para_Control_u8            		 Enable/Disable clock peripheral
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_ControlPeripheralClock(
	uint8 para_Port_u8,
	uint8 para_Control_u8
);

/**
 *  @brief          Clear ALT function.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00014
 *                  Design ID:         Port_Hw_ClearAltFunction_Activity
 *                  Hardware Register: GPIOx_AFR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint32   
 *  @param[in]      para_Port_u8            		 Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16           			 Pin Number
 *  @arg            uint32   
 *  @param[in]      para_AltFunction_Number_u32      ALT function number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_ClearAltFunction(
	uint8 para_Port_u8,
    uint16 para_Pin_u16,
	uint32 para_AltFunction_Number_u32
);


/**
 *  @brief          Port Output direction Disable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00015
 *                  Design ID:         Port_Hw_DisableOutputDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_DisableOutputDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);


/*********************************************************************************************************************************************/


/**
 *  @brief          Set output pin for port pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00016
 *                  Design ID:         Port_Hw_SetPin_Activity
 *                  Hardware Register: GPIOx_ODR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_SetPin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);

/**
 *  @brief          Reset output pin for port pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00017
 *                  Design ID:         Port_Hw_ResetPin_Activity
 *                  Hardware Register: GPIOx_ODR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_ResetPin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);


/**
 *  @brief          Toggle output pin for port pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00018
 *                  Design ID:         Port_Hw_TogglePin_Activity
 *                  Hardware Register: GPIOx_ODR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_TogglePin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);


/**
 *  @brief          Enable clock port.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00019
 *                  Design ID:         Port_Hw_EnableClockPort_Activity
 *                  Hardware Register: RCC_AHB1ENR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_EnableClockPort(
    uint8 para_Port_u8
);

/**
 *  @brief          Disable clock port.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00020
 *                  Design ID:         Port_Hw_DisableClockPort_Activity
 *                  Hardware Register: RCC_AHB1ENR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *
 *  @return         None     
 *  @retval         None                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_DisableClockPort(
    uint8 para_Port_u8
);

/**
 *  @brief          Read input of pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00021
 *                  Design ID:         Port_Hw_ReadInputPin_Activity
 *                  Hardware Register: GPIOx_IDR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         boolean     
 *  @retval         TRUE               Value of bit is Enable                                     
 *  @return         boolean     
 *  @retval         FALSE              Value of bit is Disable                                 
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
boolean Port_Hw_ReadInputPin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);

/**
 *  @brief          Read input of Port.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00022
 *                  Design ID:         Port_Hw_ReadInputPort_Activity
 *                  Hardware Register: GPIOx_IDR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *
 *  @return         uint16     
 *  @retval         l_Return_Value_u16       Value of port                                                                  
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint16 Port_Hw_ReadInputPort(
    uint8 para_Port_u8
);

/**
 *  @brief          Read Port output data port pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00023
 *                  Design ID:         Port_Hw_ReadOutputPin_Activity
 *                  Hardware Register: GPIOx_IDR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         boolean     
 *  @retval         TRUE               Value of bit is HIGH                                   
 *  @return         boolean     
 *  @retval         FALSE              Value of bit is LOW                                 
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
boolean Port_Hw_ReadOutputPin(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);

/**
 *  @brief          Port Output Enable.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_XXXXX
 *                  Design ID:         Port_Hw_ReadDir_Activity
 *                  Hardware Register: GPIOx_MODER
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8       Port Number
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         uint8     
 *  @retval         0U                 Input                                           
 *  @return         uint8     
 *  @retval         1U                 Output                                           
 *  @return         uint8     
 *  @retval         2U                 ALT function                                           
 *  @return         uint8     
 *  @retval         3U                 Analog mode                                           
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
uint8 Port_Hw_ReadDir(
    uint8 para_Port_u8,
    uint16 para_Pin_u16
);


/**
 *  @brief          Read input of Port.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00022
 *                  Design ID:         Port_Hw_WritePort_Activity
 *                  Hardware Register: GPIOx_ODR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_Port_u8           Port Number
 *  @arg            uint16   
 *  @param[in]      para_PortValue_u16     Port value
 *
 *  @return         None     
 *  @retval         None                                                                         
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_WritePort(
    uint8 para_Port_u8,
	uint16 para_PortValue_u16
);

/**
 *  @brief          PORT IRQ Handing.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00024
 *                  Design ID:         Port_Hw_IRQHandling_Activity
 *                  Hardware Register: EXTI_PR
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint16   
 *  @param[in]      para_Pin_u16       Pin Number
 *
 *  @return         None     
 *  @retval         None                            
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Port_Hw_IRQHandling(
    uint16 para_Pin_u16
);

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* PORT_HW_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
