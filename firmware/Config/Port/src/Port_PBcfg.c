/**
 * @file Port_PBcfg.c
 * @brief Post-Build Configuration for STM32F407VG (4 LEDs PD12..PD15, User Button PA0)
 * @note AUTOSAR R25-11
 */

#include "Port.h"

static const Port_PinConfigType Port_PinConfigs[] = {
    /* 0: PA0 - User Button (Input, Pull-down) */
    {
        .PinId                  = 0U,
        .Direction              = PORT_PIN_IN,
        .Level                  = PORT_PIN_LEVEL_LOW,
        .Pull                   = PORT_PULL_DOWN,
        .OutputType             = PORT_OTYPE_PP,
        .Speed                  = PORT_SPEED_LOW,
        .Mode                   = 0U,
        .PinDirectionChangeable = TRUE,
        .PinModeChangeable      = TRUE
    },
    /* 1: PD12 - LD4 Green LED (Output, Low level initially) */
    {
        .PinId                  = (3U * 16U) + 12U,
        .Direction              = PORT_PIN_OUT,
        .Level                  = PORT_PIN_LEVEL_LOW,
        .Pull                   = PORT_PULL_NONE,
        .OutputType             = PORT_OTYPE_PP,
        .Speed                  = PORT_SPEED_MEDIUM,
        .Mode                   = 0U,
        .PinDirectionChangeable = TRUE,
        .PinModeChangeable      = TRUE
    },
    /* 2: PD13 - LD3 Orange LED (Output, Low level initially) */
    {
        .PinId                  = (3U * 16U) + 13U,
        .Direction              = PORT_PIN_OUT,
        .Level                  = PORT_PIN_LEVEL_LOW,
        .Pull                   = PORT_PULL_NONE,
        .OutputType             = PORT_OTYPE_PP,
        .Speed                  = PORT_SPEED_MEDIUM,
        .Mode                   = 0U,
        .PinDirectionChangeable = TRUE,
        .PinModeChangeable      = TRUE
    },
    /* 3: PD14 - LD5 Red LED (Output, Low level initially) */
    {
        .PinId                  = (3U * 16U) + 14U,
        .Direction              = PORT_PIN_OUT,
        .Level                  = PORT_PIN_LEVEL_LOW,
        .Pull                   = PORT_PULL_NONE,
        .OutputType             = PORT_OTYPE_PP,
        .Speed                  = PORT_SPEED_MEDIUM,
        .Mode                   = 0U,
        .PinDirectionChangeable = TRUE,
        .PinModeChangeable      = TRUE
    },
    /* 4: PD15 - LD6 Blue LED (Output, Low level initially) */
    {
        .PinId                  = (3U * 16U) + 15U,
        .Direction              = PORT_PIN_OUT,
        .Level                  = PORT_PIN_LEVEL_LOW,
        .Pull                   = PORT_PULL_NONE,
        .OutputType             = PORT_OTYPE_PP,
        .Speed                  = PORT_SPEED_MEDIUM,
        .Mode                   = 0U,
        .PinDirectionChangeable = TRUE,
        .PinModeChangeable      = TRUE
    }
};

const Port_ConfigType Port_Config = {
    .NumPins    = 5U,
    .PinConfigs = Port_PinConfigs
};

/* EOF Port_PBcfg.c */
