#include "Port_Ip.h"
#include "MemMap.h"

#define RCC_BASE      0x40023800U
#define RCC_AHB1ENR   (*(volatile uint32 *)(RCC_BASE + 0x030U))

#define GPIO_BASE(port) (0x40020000U + ((uint32)(port) * 0x400U))

#define GPIO_MODER(port)   (*(volatile uint32 *)(GPIO_BASE(port) + 0x00U))
#define GPIO_OTYPER(port)  (*(volatile uint32 *)(GPIO_BASE(port) + 0x04U))
#define GPIO_OSPEEDR(port) (*(volatile uint32 *)(GPIO_BASE(port) + 0x08U))
#define GPIO_PUPDR(port)   (*(volatile uint32 *)(GPIO_BASE(port) + 0x0CU))
#define GPIO_BSRR(port)    (*(volatile uint32 *)(GPIO_BASE(port) + 0x18U))
#define GPIO_AFRL(port)    (*(volatile uint32 *)(GPIO_BASE(port) + 0x20U))
#define GPIO_AFRH(port)    (*(volatile uint32 *)(GPIO_BASE(port) + 0x24U))

#define PORT_SWD_PORT 0U /* GPIOA */
#define PORT_SWD_PIN_CK 14U
#define PORT_SWD_PIN_IO 13U

void Port_Ip_Init(const Port_Ip_ConfigType * const configPtr)
{
    uint16 i;
    if (configPtr != NULL_PTR)
    {
        for (i = 0U; i < configPtr->pinCount; i++)
        {
            const Port_Ip_PinConfigType *pinCfg = &configPtr->pins[i];
            Port_Ip_PortType port = pinCfg->port;
            Port_Ip_PinType pin = pinCfg->pin;

            /* Protect SWD PA13, PA14 */
            if ((port == PORT_SWD_PORT) && ((pin == PORT_SWD_PIN_CK) || (pin == PORT_SWD_PIN_IO)))
            {
                continue;
            }

            /* Enable GPIO clock */
            RCC_AHB1ENR |= (1UL << (uint32)port);

            /* [SWS_Port_00055] Set output latch default level before setting direction */
            if (pinCfg->direction == PORT_IP_PIN_OUT)
            {
                if (pinCfg->initLevel != 0U)
                {
                    GPIO_BSRR(port) = (1UL << (uint32)pin);
                }
                else
                {
                    GPIO_BSRR(port) = (1UL << ((uint32)pin + 16U));
                }
            }

            /* Configure Output Type */
            {
                uint32 otyper = GPIO_OTYPER(port);
                otyper &= ~(1UL << (uint32)pin);
                otyper |= ((uint32)pinCfg->outputMode << (uint32)pin);
                GPIO_OTYPER(port) = otyper;
            }

            /* Configure Speed */
            {
                uint32 ospeedr = GPIO_OSPEEDR(port);
                ospeedr &= ~(3UL << ((uint32)pin * 2U));
                ospeedr |= ((uint32)pinCfg->speed << ((uint32)pin * 2U));
                GPIO_OSPEEDR(port) = ospeedr;
            }

            /* Configure Pull-up/Pull-down */
            {
                uint32 pupdr = GPIO_PUPDR(port);
                pupdr &= ~(3UL << ((uint32)pin * 2U));
                pupdr |= ((uint32)pinCfg->pull << ((uint32)pin * 2U));
                GPIO_PUPDR(port) = pupdr;
            }

            /* Configure Alternate Function */
            if (pin < 8U)
            {
                uint32 afrl = GPIO_AFRL(port);
                afrl &= ~(15UL << ((uint32)pin * 4U));
                afrl |= (pinCfg->altFunction << ((uint32)pin * 4U));
                GPIO_AFRL(port) = afrl;
            }
            else
            {
                uint32 afrh = GPIO_AFRH(port);
                afrh &= ~(15UL << (((uint32)pin - 8U) * 4U));
                afrh |= (pinCfg->altFunction << (((uint32)pin - 8U) * 4U));
                GPIO_AFRH(port) = afrh;
            }

            /* Configure Mode (MODER) */
            {
                uint32 moder = GPIO_MODER(port);
                moder &= ~(3UL << ((uint32)pin * 2U));
                moder |= ((uint32)pinCfg->direction << ((uint32)pin * 2U));
                GPIO_MODER(port) = moder;
            }
        }
    }
}

void Port_Ip_SetPinDirection(Port_Ip_PortType port, Port_Ip_PinType pin, Port_Ip_PinDirectionType direction)
{
    if (!((port == PORT_SWD_PORT) && ((pin == PORT_SWD_PIN_CK) || (pin == PORT_SWD_PIN_IO))))
    {
        uint32 moder = GPIO_MODER(port);
        moder &= ~(3UL << ((uint32)pin * 2U));
        moder |= ((uint32)direction << ((uint32)pin * 2U));
        GPIO_MODER(port) = moder;
    }
}

void Port_Ip_RefreshPortDirection(const Port_Ip_ConfigType * const configPtr)
{
    uint16 i;
    if (configPtr != NULL_PTR)
    {
        for (i = 0U; i < configPtr->pinCount; i++)
        {
            const Port_Ip_PinConfigType *pinCfg = &configPtr->pins[i];
            if (pinCfg->pinDirChangeable != FALSE)
            {
                Port_Ip_SetPinDirection(pinCfg->port, pinCfg->pin, pinCfg->direction);
            }
        }
    }
}

void Port_Ip_SetPinMode(Port_Ip_PortType port, Port_Ip_PinType pin, Port_Ip_PinModeType mode)
{
    if (!((port == PORT_SWD_PORT) && ((pin == PORT_SWD_PIN_CK) || (pin == PORT_SWD_PIN_IO))))
    {
        if (pin < 8U)
        {
            uint32 afrl = GPIO_AFRL(port);
            afrl &= ~(15UL << ((uint32)pin * 4U));
            afrl |= (mode << ((uint32)pin * 4U));
            GPIO_AFRL(port) = afrl;
        }
        else
        {
            uint32 afrh = GPIO_AFRH(port);
            afrh &= ~(15UL << (((uint32)pin - 8U) * 4U));
            afrh |= (mode << (((uint32)pin - 8U) * 4U));
            GPIO_AFRH(port) = afrh;
        }
    }
}

/* EOF Port_Ip.c */
