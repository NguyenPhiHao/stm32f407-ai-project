#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

#include <stdint.h>

#ifndef TRUE
#define TRUE  (1U)
#endif

#ifndef FALSE
#define FALSE (0U)
#endif

typedef uint8_t   boolean;
typedef uint8_t   uint8;
typedef uint16_t  uint16;
typedef uint32_t  uint32;
typedef int8_t    sint8;
typedef int16_t   sint16;
typedef int32_t   sint32;

#endif /* PLATFORM_TYPES_H */
/* EOF Platform_Types.h */
