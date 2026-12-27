#include "Port.h"
#include "Port_Ipc.h"
#include "Port_VersionInfo.h"
#include "Det.h"
#include "MemMap.h"

static boolean Port_InitStatus = FALSE;
static const Port_ConfigType *Port_ConfigPtr = NULL_PTR;

void Port_Init(const Port_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR)
    {
        #if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x00U, PORT_E_PARAM_CONFIG);
        #endif
    }
    else
    {
        Port_ConfigPtr = ConfigPtr;
        Port_Ipc_Init((const Port_Ip_ConfigType *)ConfigPtr);
        Port_InitStatus = TRUE;
    }
}

void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (Port_InitStatus == FALSE)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x01U, PORT_E_UNINIT);
        return;
    }
    if (Pin >= Port_ConfigPtr->pinCount)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x01U, PORT_E_PARAM_PIN);
        return;
    }
    if (Port_ConfigPtr->pins[Pin].pinDirChangeable == FALSE)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x01U, PORT_E_DIRECTION_UNCHANGEABLE);
        return;
    }
    #endif

    Port_Ipc_SetPinDirection(Port_ConfigPtr->pins[Pin].port, Port_ConfigPtr->pins[Pin].pin, Direction);
}

void Port_RefreshPortDirection(void)
{
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (Port_InitStatus == FALSE)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x02U, PORT_E_UNINIT);
        return;
    }
    #endif

    Port_Ipc_RefreshPortDirection((const Port_Ip_ConfigType *)Port_ConfigPtr);
}

void Port_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (versioninfo == NULL_PTR)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x03U, PORT_E_PARAM_POINTER);
        return;
    }
    #endif

    versioninfo->vendorID = PORT_VENDOR_ID;
    versioninfo->moduleID = PORT_MODULE_ID;
    versioninfo->sw_major_version = PORT_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = PORT_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = PORT_SW_PATCH_VERSION;
}

void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (Port_InitStatus == FALSE)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x04U, PORT_E_UNINIT);
        return;
    }
    if (Pin >= Port_ConfigPtr->pinCount)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x04U, PORT_E_PARAM_PIN);
        return;
    }
    if (Port_ConfigPtr->pins[Pin].pinModeChangeable == FALSE)
    {
        (void)Det_ReportError(PORT_MODULE_ID, 0U, 0x04U, PORT_E_MODE_UNCHANGEABLE);
        return;
    }
    #endif

    Port_Ipc_SetPinMode(Port_ConfigPtr->pins[Pin].port, Port_ConfigPtr->pins[Pin].pin, Mode);
}

/* EOF Port.c */
