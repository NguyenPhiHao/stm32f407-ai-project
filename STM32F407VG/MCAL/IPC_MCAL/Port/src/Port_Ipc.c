/**
 * @file Port_Ipc.c
 * @brief IPC Wrapper Implementation for Port Driver
 * @note Connects HLD Port types/structures to STM32F407VG IP layer
 */

#include "Port_Ipc.h"
#include "Std_Types.h"

/* Static translation buffers */
static Port_Ip_PinConfigType Port_Ip_PinsBuffer[32];
static Port_Ip_ConfigType Port_Ip_ConfigContainer;

void Port_Ipc_Init(const Port_ConfigType* ConfigPtr)
{
    if (ConfigPtr != NULL_PTR)
    {
        uint32 i;
        uint32 numPins = ConfigPtr->NumPins;
        if (numPins > 32U)
        {
            numPins = 32U;
        }

        for (i = 0U; i < numPins; i++)
        {
            const Port_PinConfigType* hldPin = &ConfigPtr->PinConfigs[i];

            Port_Ip_PinsBuffer[i].portIndex = (uint8)(hldPin->PinId / 16U);
            Port_Ip_PinsBuffer[i].pinIndex  = (uint8)(hldPin->PinId % 16U);
            
            Port_Ip_PinsBuffer[i].direction = (hldPin->Direction == PORT_PIN_OUT) ? PORT_IP_PIN_OUT : PORT_IP_PIN_IN;
            Port_Ip_PinsBuffer[i].level     = (hldPin->Level == PORT_PIN_LEVEL_HIGH) ? PORT_IP_PIN_LEVEL_HIGH : PORT_IP_PIN_LEVEL_LOW;
            
            switch (hldPin->Pull)
            {
                case PORT_PULL_UP:
                    Port_Ip_PinsBuffer[i].pull = PORT_IP_PULL_UP;
                    break;
                case PORT_PULL_DOWN:
                    Port_Ip_PinsBuffer[i].pull = PORT_IP_PULL_DOWN;
                    break;
                case PORT_PULL_NONE:
                default:
                    Port_Ip_PinsBuffer[i].pull = PORT_IP_PULL_NONE;
                    break;
            }

            Port_Ip_PinsBuffer[i].outputType = (hldPin->OutputType == PORT_OTYPE_OD) ? PORT_IP_OTYPE_OD : PORT_IP_OTYPE_PP;
            
            switch (hldPin->Speed)
            {
                case PORT_SPEED_MEDIUM:
                    Port_Ip_PinsBuffer[i].speed = PORT_IP_SPEED_MEDIUM;
                    break;
                case PORT_SPEED_HIGH:
                    Port_Ip_PinsBuffer[i].speed = PORT_IP_SPEED_HIGH;
                    break;
                case PORT_SPEED_VERY_HIGH:
                    Port_Ip_PinsBuffer[i].speed = PORT_IP_SPEED_VERY_HIGH;
                    break;
                case PORT_SPEED_LOW:
                default:
                    Port_Ip_PinsBuffer[i].speed = PORT_IP_SPEED_LOW;
                    break;
            }

            Port_Ip_PinsBuffer[i].mode = (Port_Ip_PinModeType)hldPin->Mode;
            Port_Ip_PinsBuffer[i].pinDirectionChangeable = hldPin->PinDirectionChangeable;
            Port_Ip_PinsBuffer[i].pinModeChangeable      = hldPin->PinModeChangeable;
        }

        Port_Ip_ConfigContainer.numPins = numPins;
        Port_Ip_ConfigContainer.pins = Port_Ip_PinsBuffer;

        Port_Ip_Init(&Port_Ip_ConfigContainer);
    }
}

void Port_Ipc_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    Port_Ip_PinDirectionType ipDir = (Direction == PORT_PIN_OUT) ? PORT_IP_PIN_OUT : PORT_IP_PIN_IN;
    Port_Ip_SetPinDirection((Port_Ip_PinType)Pin, ipDir);
}

void Port_Ipc_RefreshPortDirection(const Port_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
    Port_Ip_RefreshPortDirection(&Port_Ip_ConfigContainer);
}

void Port_Ipc_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    Port_Ip_SetPinMode((Port_Ip_PinType)Pin, (Port_Ip_PinModeType)Mode);
}

/* EOF Port_Ipc.c */
