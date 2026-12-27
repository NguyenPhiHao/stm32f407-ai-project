/**
 * @file Port.c
 * @brief AUTOSAR R25-11 Port Driver High-Level Implementation
 * @note Module ID 124
 */

#include "Port.h"
#include "Port_Ipc.h"
#include "Det.h"
#include "MemMap.h"

#define PORT_INSTANCE_ID      (0U)

static boolean Port_Initialized = FALSE;
static const Port_ConfigType* Port_ConfigPtr_Saved = NULL_PTR;

void Port_Init(const Port_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID, PORT_E_PARAM_CONFIG);
        return;
    }

    Port_ConfigPtr_Saved = ConfigPtr;
    Port_Initialized = TRUE;

    Port_Ipc_Init(ConfigPtr);
}

void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    if (Port_Initialized == FALSE)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINDIRECTION_SID, PORT_E_UNINIT);
        return;
    }

    if (Pin >= (Port_PinType)(Port_ConfigPtr_Saved->NumPins))
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINDIRECTION_SID, PORT_E_PARAM_PIN);
        return;
    }

    if (Port_ConfigPtr_Saved->PinConfigs[Pin].PinDirectionChangeable == FALSE)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINDIRECTION_SID, PORT_E_DIRECTION_UNCHANGEABLE);
        return;
    }

    Port_Ipc_SetPinDirection(Pin, Direction);
}

void Port_RefreshPortDirection(const Port_ConfigType* ConfigPtr)
{
    if (Port_Initialized == FALSE)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_REFRESHPORTDIRECTION_SID, PORT_E_UNINIT);
        return;
    }

    if (ConfigPtr == NULL_PTR)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_REFRESHPORTDIRECTION_SID, PORT_E_PARAM_POINTER);
        return;
    }

    Port_Ipc_RefreshPortDirection(ConfigPtr);
}

void Port_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo == NULL_PTR)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_GETVERSIONINFO_SID, PORT_E_PARAM_POINTER);
        return;
    }

    versioninfo->vendorID         = PORT_VENDOR_ID;
    versioninfo->moduleID         = PORT_MODULE_ID;
    versioninfo->sw_major_version = PORT_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = PORT_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = PORT_SW_PATCH_VERSION;
}

void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    if (Port_Initialized == FALSE)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINMODE_SID, PORT_E_UNINIT);
        return;
    }

    if (Pin >= (Port_PinType)(Port_ConfigPtr_Saved->NumPins))
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINMODE_SID, PORT_E_PARAM_PIN);
        return;
    }

    if (Port_ConfigPtr_Saved->PinConfigs[Pin].PinModeChangeable == FALSE)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SETPINMODE_SID, PORT_E_MODE_UNCHANGEABLE);
        return;
    }

    Port_Ipc_SetPinMode(Pin, Mode);
}

/* EOF Port.c */
