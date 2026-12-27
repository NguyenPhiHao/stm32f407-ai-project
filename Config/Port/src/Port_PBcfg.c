#include "Port.h"
#include "MemMap.h"

static const Port_Ip_PinConfigType Port_Pins[] = {
    /* PD12: LED1 (Output, Push-Pull, Low Speed, No Pull, Init Level 0) */
    { 12U, 3U, PORT_IP_PIN_OUT, PORT_IP_PULL_NONE, PORT_IP_PUSH_PULL, PORT_IP_SPEED_LOW, 0U, 0U, TRUE, TRUE },
    /* PD13: LED2 */
    { 13U, 3U, PORT_IP_PIN_OUT, PORT_IP_PULL_NONE, PORT_IP_PUSH_PULL, PORT_IP_SPEED_LOW, 0U, 0U, TRUE, TRUE },
    /* PD14: LED3 */
    { 14U, 3U, PORT_IP_PIN_OUT, PORT_IP_PULL_NONE, PORT_IP_PUSH_PULL, PORT_IP_SPEED_LOW, 0U, 0U, TRUE, TRUE },
    /* PD15: LED4 */
    { 15U, 3U, PORT_IP_PIN_OUT, PORT_IP_PULL_NONE, PORT_IP_PUSH_PULL, PORT_IP_SPEED_LOW, 0U, 0U, TRUE, TRUE },
    /* PA0: User Button (Input, Pull-Down) */
    { 0U, 0U, PORT_IP_PIN_IN, PORT_IP_PULL_DOWN, PORT_IP_PUSH_PULL, PORT_IP_SPEED_LOW, 0U, 0U, TRUE, TRUE }
};

const Port_ConfigType Port_Config = {
    5U,
    Port_Pins
};

/* EOF Port_PBcfg.c */
