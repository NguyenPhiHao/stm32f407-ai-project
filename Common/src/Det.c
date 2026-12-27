#include "Det.h"

static volatile uint16 Det_LastModuleId = 0U;
static volatile uint8  Det_LastApiId    = 0U;
static volatile uint8  Det_LastErrorId  = 0U;

Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
    (void)InstanceId;
    Det_LastModuleId = ModuleId;
    Det_LastApiId    = ApiId;
    Det_LastErrorId  = ErrorId;
    return E_OK;
}
/* EOF Det.c */
