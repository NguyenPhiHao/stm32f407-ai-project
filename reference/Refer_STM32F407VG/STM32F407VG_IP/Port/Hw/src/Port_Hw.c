/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 * 
 * File Name: Port_Hw.c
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

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/

#include "Port_Hw.h"

/*------------------------------------------------------------------------------------------------|
| SOURCE FILE VERSION                                                                             |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| FILE VERSION CHECK                                                                              |
|------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------------|
| LOCAL MACROS                                                                                    |
|------------------------------------------------------------------------------------------------*/

/***********************************************************************************************************************
 *                                                      EXTERN
 **********************************************************************************************************************/

/*------------------------------------------------------------------------------------------------|
| LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)                                                      |
|------------------------------------------------------------------------------------------------*/

/***********************************************************************************************************************
 *                                                  LOCAL CONSTANTS
 **********************************************************************************************************************/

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
)
{
	/* Chip is not support so set all pin to analog */
	Port_Hw_EnableAnalog(para_Port_u8, para_Pin_u16);
}

/**
 *  @brief          Setting speed for pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00005
 *                  Design ID:         Port_Hw_SettingSpeed_Activity
 *                  Hardware Register: GPIOx_MODER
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
)
{
    uint32 Temp=0;

	Temp = para_Speed_u32 << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->OSPEEDR &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Setting speed */
    GET_PORT_BASEADDR(para_Port_u8)->OSPEEDR |= Temp;
}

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
)
{
    uint32 Temp=0;

	Temp = para_PUPD_u32 << (2U * (uint32)para_Pin_u16);
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->PUPDR &=~ (0x03U << (2U * (uint32)para_Pin_u16));
	/* Setting PUPD */
    GET_PORT_BASEADDR(para_Port_u8)->PUPDR |= Temp;
}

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
)
{
    uint32 Temp=0;

	Temp = para_OpenDrain_u32 << (uint32)para_Pin_u16;
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->OTYPER &=~ (0x01U << (uint32)para_Pin_u16);
	/* Setting OpenDrain/PushPull */
    GET_PORT_BASEADDR(para_Port_u8)->OTYPER |= Temp;
}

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
)
{
    uint32 Temp=0;

	Temp = (uint32)0x01U << (uint32)para_Pin_u16;
    GET_PORT_BASEADDR(para_Port_u8)->LCKR |= Temp;
}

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
)
{
    uint32 Temp=0;

	Temp = (uint32)0x01U << (uint32)para_Pin_u16;
	GET_PORT_BASEADDR(para_Port_u8)->LCKR &=~ Temp;

}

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
)
{
    uint8 l_Temp1_u8;
    uint8 l_Temp2_u8;
    uint8 l_PortCode_u8;

    switch(para_RSFL_u8)
    {
        case PORT_GPIO_HW_PIN_IT_FT:
            /* Configure the FTSR */
			EXTI->FTSR |= ( 0x01U << (uint32)para_Pin_u16);
			/* Clear the corresponding RTSR bit */
			EXTI->RTSR &=~ ( 0x01U << (uint32)para_Pin_u16);
            break;
        case PORT_GPIO_HW_PIN_IT_RT:
            /* Configure the RTSR */
			EXTI->RTSR |= ( 0x01U << (uint32)para_Pin_u16);
			/* Clear the corresponding FTSR bit */
			EXTI->FTSR &=~ ( 0x01U << (uint32)para_Pin_u16);
            break;
        case PORT_GPIO_HW_PIN_IT_RFT:
            /* Configure the both FTSR and RTSR */
			EXTI->RTSR |= ( 0x01U << (uint32)para_Pin_u16);
			EXTI->FTSR |= ( 0x01U << (uint32)para_Pin_u16);
            break;
    }

    /* Configure the GPIO port selection in SYSCFG_EXTICR */
    l_Temp1_u8 = para_Pin_u16 / 4 ;
	l_Temp2_u8 = para_Pin_u16 % 4;
    l_PortCode_u8 = GPIO_BASEADDR_TO_CODE(GET_PORT_BASEADDR(para_Port_u8));
    SYSCFG_PCLK_EN();
    SYSCFG->EXTICR[l_Temp1_u8] = l_PortCode_u8 << ( l_Temp2_u8 * 4);

    /* Enable the exti interrupt delivery using IMR (Interrupt mask register)*/
	EXTI->IMR |= ( 0x01U << (uint32)para_Pin_u16);

}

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
)
{
    uint8 l_Temp1_u8;
    uint8 l_Temp2_u8;

    l_Temp1_u8 = para_Pin_u16 / 8;
	l_Temp2_u8 = para_Pin_u16  % 8;

    /* Clearing 4 bit, after that set 4 bit for ALT function */
    GET_PORT_BASEADDR(para_Port_u8)->AFR[l_Temp1_u8] &= ~(0xF << ( 4 * l_Temp2_u8 ) ); 
	GET_PORT_BASEADDR(para_Port_u8)->AFR[l_Temp1_u8] |= (para_AltFunction_Number_u32 << ( 4 * l_Temp2_u8 ) );
}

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
)
{
    uint8 l_Temp1_u8;
    uint8 l_Temp2_u8;

    l_Temp1_u8 = para_Pin_u16 / 8;
	l_Temp2_u8 = para_Pin_u16  % 8;

    /* Clearing 4 bit, after that set 4 bit for ALT function */
    GET_PORT_BASEADDR(para_Port_u8)->AFR[l_Temp1_u8] &= ~(0xF << ( 4 * l_Temp2_u8 ) ); 
	(void)para_AltFunction_Number_u32;
}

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
)
{
    if(ENABLE == para_Control_u8)
    {
        if(GET_PORT_BASEADDR(para_Port_u8) == GPIOA)
		{
			GPIOA_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOB)
		{
			GPIOB_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOC)
		{
			GPIOC_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOD)
		{
			GPIOD_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOE)
		{
			GPIOE_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOF)
		{
			GPIOF_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOG)
		{
			GPIOG_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOH)
		{
			GPIOH_PCLK_EN();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOI)
		{
			GPIOI_PCLK_EN();
		}
    }
    else
    {
        if(GET_PORT_BASEADDR(para_Port_u8) == GPIOA)
		{
			GPIOA_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOB)
		{
			GPIOB_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOC)
		{
			GPIOC_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOD)
		{
			GPIOD_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOE)
		{
			GPIOE_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOF)
		{
			GPIOF_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOG)
		{
			GPIOG_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOH)
		{
			GPIOH_PCLK_DI();
		}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOI)
		{
			GPIOI_PCLK_DI();
		}
    }
}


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
)
{
	/* Clear two bit of mode */
	GET_PORT_BASEADDR(para_Port_u8)->MODER &=~ (0x03U << (2U * (uint32)para_Pin_u16));
}


/**********************************************************************************************************************************************/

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
)
{
	GET_PORT_BASEADDR(para_Port_u8)->ODR |= (1U << para_Pin_u16);
}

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
)
{
	GET_PORT_BASEADDR(para_Port_u8)->ODR &=~ (1U << para_Pin_u16);
}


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
)
{
	GET_PORT_BASEADDR(para_Port_u8)->ODR ^= (1U << para_Pin_u16);
}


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
)
{
	if(GET_PORT_BASEADDR(para_Port_u8) == GPIOA)
	{
		GPIOA_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOB)
	{
		GPIOB_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOC)
	{
		GPIOC_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOD)
	{
		GPIOD_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOE)
	{
		GPIOE_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOF)
	{
		GPIOF_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOG)
	{
		GPIOG_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOH)
	{
		GPIOH_PCLK_EN();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOI)
	{
		GPIOI_PCLK_EN();
	}
}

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
)
{
	if(GET_PORT_BASEADDR(para_Port_u8) == GPIOA)
	{
		GPIOA_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOB)
	{
		GPIOB_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOC)
	{
		GPIOC_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOD)
	{
		GPIOD_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOE)
	{
		GPIOE_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOF)
	{
		GPIOF_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOG)
	{
		GPIOG_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOH)
	{
		GPIOH_PCLK_DI();
	}else if (GET_PORT_BASEADDR(para_Port_u8) == GPIOI)
	{
		GPIOI_PCLK_DI();
	}
}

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
)
{
	boolean l_Return_Value_bool;
	l_Return_Value_bool = (boolean)((GET_PORT_BASEADDR(para_Port_u8)->IDR >> para_Pin_u16) & 0x00000001U);
}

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
)
{
	uint16 l_Return_Value_u16;
	l_Return_Value_u16 = (uint16)(GET_PORT_BASEADDR(para_Port_u8)->IDR);
	return l_Return_Value_u16;
}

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
)
{
	GET_PORT_BASEADDR(para_Port_u8)->ODR = (uint32)para_PortValue_u16;
}

/**
 *  @brief          Read Port output data port pin.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            PORT_HW_00023
 *                  Design ID:         Port_Hw_ReadOutputPin_Activity
 *                  Hardware Register: GPIOx_ODR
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
)
{
	boolean l_Return_Value_bool;
	l_Return_Value_bool = (boolean)((GET_PORT_BASEADDR(para_Port_u8)->ODR >> para_Pin_u16) & 0x00000001U);
}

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
)
{
	uint8 l_CurrentDir_u8 = 0;
	l_CurrentDir_u8 = (GET_PORT_BASEADDR(para_Port_u8)->MODER >> (2U * (uint32)para_Pin_u16)) & 0x03U;
	return l_CurrentDir_u8;
}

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
)
{
	/* Clear the EXTI PR register corresponding to the pin number */
	if(EXTI->PR & ( 1 << para_Pin_u16))
	{
		EXTI->PR |= ( 1 << para_Pin_u16);
	}
}

#define STOP_CODE
#include "MemMap.h"


#ifdef __cplusplus
}
#endif

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
