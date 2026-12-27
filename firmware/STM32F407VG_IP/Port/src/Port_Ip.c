/**
 * @file Port_Ip.c
 * @brief Low-level IP Driver Implementation for STM32F407VG Port Driver
 * @note Direct register access for STM32F407VGT6 (RCC, GPIO)
 */

#include "Port_Ip.h"

/* RCC Base and AHB1ENR */
#define RCC_BASE          (0x40023800U)
#define RCC_AHB1ENR       (*(volatile uint32*)(RCC_BASE + 0x30U))

/* GPIO Base Addresses */
#define GPIOA_BASE        (0x40020000U)
#define GPIOB_BASE        (0x40020400U)
#define GPIOC_BASE        (0x40020800U)
#define GPIOD_BASE        (0x40020C00U)
#define GPIOE_BASE        (0x40021000U)
#define GPIOF_BASE        (0x40021400U)
#define GPIOG_BASE        (0x40021800U)
#define GPIOH_BASE        (0x40021C00U)

typedef struct {
    volatile uint32 MODER;
    volatile uint32 OTYPER;
    volatile uint32 OSPEEDR;
    volatile uint32 PUPDR;
    volatile uint32 IDR;
    volatile uint32 ODR;
    volatile uint32 BSRR;
    volatile uint32 LCKR;
    volatile uint32 AFR[2];
} STM32_GPIO_TypeDef;

#define GPIO_PTR(portIdx) ((STM32_GPIO_TypeDef*)((portIdx) == 0U ? GPIOA_BASE : \
                                                (portIdx) == 1U ? GPIOB_BASE : \
                                                (portIdx) == 2U ? GPIOC_BASE : \
                                                (portIdx) == 3U ? GPIOD_BASE : \
                                                (portIdx) == 4U ? GPIOE_BASE : \
                                                (portIdx) == 5U ? GPIOF_BASE : \
                                                (portIdx) == 6U ? GPIOG_BASE : GPIOH_BASE))

/* Static cache of pin configuration pointer for RefreshPortDirection & runtime updates */
static const Port_Ip_ConfigType* Port_Ip_SavedConfigPtr = NULL_PTR;

void Port_Ip_Init(const Port_Ip_ConfigType* ConfigPtr)
{
    uint32 i;
    Port_Ip_SavedConfigPtr = ConfigPtr;

    if (ConfigPtr == NULL_PTR)
    {
        return;
    }

    /* Enable AHB1 clock for all configured ports */
    for (i = 0U; i < ConfigPtr->numPins; i++)
    {
        uint8 portIdx = ConfigPtr->pins[i].portIndex;
        if (portIdx <= 7U)
        {
            RCC_AHB1ENR |= (1UL << portIdx);
        }
    }

    /* Configure each pin */
    for (i = 0U; i < ConfigPtr->numPins; i++)
    {
        const Port_Ip_PinConfigType* pinCfg = &ConfigPtr->pins[i];
        uint8 portIdx = pinCfg->portIndex;
        uint8 pinIdx = pinCfg->pinIndex;

        /* Protect SWD pins PA13 and PA14 */
        if ((portIdx == 0U) && ((pinIdx == 13U) || (pinIdx == 14U)))
        {
            continue;
        }

        STM32_GPIO_TypeDef* gpio = GPIO_PTR(portIdx);

        /* [SWS_Port_00055] Set output latch level BEFORE setting direction to output */
        if (pinCfg->direction == PORT_IP_PIN_OUT)
        {
            if (pinCfg->level == PORT_IP_PIN_LEVEL_HIGH)
            {
                gpio->BSRR = (1UL << pinIdx);
            }
            else
            {
                gpio->BSRR = (1UL << (pinIdx + 16U));
            }
        }

        /* MODER: Mode (00=Input, 01=Output, 10=Alternate Function, 11=Analog) */
        gpio->MODER &= ~(3UL << (pinIdx * 2U));
        if (pinCfg->mode == 0U) /* Standard GPIO */
        {
            if (pinCfg->direction == PORT_IP_PIN_OUT)
            {
                gpio->MODER |= (1UL << (pinIdx * 2U));
            }
            /* Input is 00, already cleared */
        }
        else /* Alternate Function */
        {
            gpio->MODER |= (2UL << (pinIdx * 2U));
        }

        /* OTYPER: Output type (0=Push-pull, 1=Open-drain) */
        gpio->OTYPER &= ~(1UL << pinIdx);
        gpio->OTYPER |= ((uint32)pinCfg->outputType << pinIdx);

        /* OSPEEDR: Speed */
        gpio->OSPEEDR &= ~(3UL << (pinIdx * 2U));
        gpio->OSPEEDR |= ((uint32)pinCfg->speed << (pinIdx * 2U));

        /* PUPDR: Pull-up/down */
        gpio->PUPDR &= ~(3UL << (pinIdx * 2U));
        gpio->PUPDR |= ((uint32)pinCfg->pull << (pinIdx * 2U));

        /* Alternate Function AFR[0] (pins 0..7) or AFR[1] (pins 8..15) */
        if (pinCfg->mode > 0U)
        {
            uint8 afIdx = (pinIdx >= 8U) ? 1U : 0U;
            uint8 afShift = (pinIdx >= 8U) ? ((pinIdx - 8U) * 4U) : (pinIdx * 4U);
            gpio->AFR[afIdx] &= ~(0xFU << afShift);
            gpio->AFR[afIdx] |= (((uint32)pinCfg->mode - 1UL) << afShift);
        }
    }
}

void Port_Ip_SetPinDirection(Port_Ip_PinType Pin, Port_Ip_PinDirectionType Direction)
{
    if (Port_Ip_SavedConfigPtr != NULL_PTR)
    {
        uint32 i;
        for (i = 0U; i < Port_Ip_SavedConfigPtr->numPins; i++)
        {
            const Port_Ip_PinConfigType* pinCfg = &Port_Ip_SavedConfigPtr->pins[i];
            Port_Ip_PinType pinId = (Port_Ip_PinType)((pinCfg->portIndex * 16U) + pinCfg->pinIndex);
            if (pinId == Pin)
            {
                if (pinCfg->pinDirectionChangeable)
                {
                    STM32_GPIO_TypeDef* gpio = GPIO_PTR(pinCfg->portIndex);
                    uint8 pinIdx = pinCfg->pinIndex;
                    gpio->MODER &= ~(3UL << (pinIdx * 2U));
                    if (Direction == PORT_IP_PIN_OUT)
                    {
                        gpio->MODER |= (1UL << (pinIdx * 2U));
                    }
                }
                break;
            }
        }
    }
}

void Port_Ip_RefreshPortDirection(const Port_Ip_ConfigType* ConfigPtr)
{
    if (ConfigPtr != NULL_PTR)
    {
        uint32 i;
        for (i = 0U; i < ConfigPtr->numPins; i++)
        {
            const Port_Ip_PinConfigType* pinCfg = &ConfigPtr->pins[i];
            if (!pinCfg->pinDirectionChangeable)
            {
                STM32_GPIO_TypeDef* gpio = GPIO_PTR(pinCfg->portIndex);
                uint8 pinIdx = pinCfg->pinIndex;
                gpio->MODER &= ~(3UL << (pinIdx * 2U));
                if (pinCfg->direction == PORT_IP_PIN_OUT)
                {
                    gpio->MODER |= (1UL << (pinIdx * 2U));
                }
            }
        }
    }
}

void Port_Ip_SetPinMode(Port_Ip_PinType Pin, Port_Ip_PinModeType Mode)
{
    if (Port_Ip_SavedConfigPtr != NULL_PTR)
    {
        uint32 i;
        for (i = 0U; i < Port_Ip_SavedConfigPtr->numPins; i++)
        {
            const Port_Ip_PinConfigType* pinCfg = &Port_Ip_SavedConfigPtr->pins[i];
            Port_Ip_PinType pinId = (Port_Ip_PinType)((pinCfg->portIndex * 16U) + pinCfg->pinIndex);
            if (pinId == Pin)
            {
                if (pinCfg->pinModeChangeable)
                {
                    STM32_GPIO_TypeDef* gpio = GPIO_PTR(pinCfg->portIndex);
                    uint8 pinIdx = pinCfg->pinIndex;
                    gpio->MODER &= ~(3UL << (pinIdx * 2U));
                    if (Mode == 0U)
                    {
                        if (pinCfg->direction == PORT_IP_PIN_OUT)
                        {
                            gpio->MODER |= (1UL << (pinIdx * 2U));
                        }
                    }
                    else
                    {
                        gpio->MODER |= (2UL << (pinIdx * 2U));
                        uint8 afIdx = (pinIdx >= 8U) ? 1U : 0U;
                        uint8 afShift = (pinIdx >= 8U) ? ((pinIdx - 8U) * 4U) : (pinIdx * 4U);
                        gpio->AFR[afIdx] &= ~(0xFU << afShift);
                        gpio->AFR[afIdx] |= (((uint32)Mode - 1UL) << afShift);
                    }
                }
                break;
            }
        }
    }
}

/* EOF Port_Ip.c */
