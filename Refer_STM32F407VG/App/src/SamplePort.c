/******************************************************************************/
/* Copyright   :                                                              */
/* System Name : AUTOSAR MCAL                                                 */
/* File Name   : SamplePort.c                                                 */
/* Version     : v1.00.02                                                     */
/* Contents    : Port sample application.                                     */
/* Author      : --                                                           */
/* Note        : --                                                           */
/* History     : --                                                           */
/******************************************************************************/

/*----------------------------------------------------------------------------*/
/* include headers                                                            */
/*----------------------------------------------------------------------------*/
#include "Std_Types.h"
#include "SamplePort.h"
#include "Port.h"

/*----------------------------------------------------------------------------*/
/* type definitions                                                           */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* macros                                                                     */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* function prototype declarations                                            */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* const data declarations                                                    */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* external variables                                                         */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* static variables                                                           */
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
/* functions and function style macros                                        */
/*----------------------------------------------------------------------------*/

#if (SAMPLE_PORT_ENABLE != FALSE)

void SamplePort(void)
{
    /*
     * Initialize the Port Driver according to
     * the selected configuration variant.
     */
#if (PORT_PRECOMPILE_SUPPORT == STD_ON)
    Port_Init(NULL_PTR);
#else
    Port_Init(&Port_Config);
#endif

    /*
     * Pin must have:
     * PortPinDirectionChangeable = TRUE.
     */
    Port_SetPinDirection( PortConf_PortPin_PORT_70_P16, PORT_PIN_OUT );

    /*
     * Refresh only non-changeable pin directions.
     */
    Port_RefreshPortDirection();

    /*
     * Pin must have:
     * PortPinModeChangeable = TRUE.
     */
    Port_SetPinMode( PortConf_PortPin_PORT_70_P00, PORT_PIN_MODE_DIO_GPT );

    while (TRUE)
    {
        FUNC_NO_OPERATION;
    }
}

#endif
/* EOF SamplePort.c ***********************************************************/