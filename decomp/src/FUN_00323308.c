/* amx_NameLength (Small/Pawn, amx.c): tamanho maximo de um nome no arquivo AMX. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

#define PACKED __attribute__((packed))

typedef struct {
    u8 *base PACKED;
} PACKED AMX;

typedef struct {
    s32 size PACKED;
    u16 magic PACKED;
    s8 file_version;
    s8 amx_version;
    s16 flags PACKED;
    s16 defsize PACKED;
    s32 cod PACKED;
    s32 dat PACKED;
    s32 hea PACKED;
    s32 stp PACKED;
    s32 cip PACKED;
    s32 publics PACKED;
    s32 natives PACKED;
    s32 libraries PACKED;
    s32 pubvars PACKED;
    s32 tags PACKED;
    s32 nametable PACKED;
} PACKED AMX_HEADER;

typedef struct {
    s32 address PACKED;
    s32 nameofs PACKED;
} PACKED AMX_FUNCSTUBNT;

s32 amx_NameLength(AMX *amx, s32 *length)
{
    AMX_HEADER *hdr = (AMX_HEADER *)amx->base;

    if (hdr->defsize == sizeof(AMX_FUNCSTUBNT)) {
        u16 *namelength = (u16 *)(amx->base + hdr->nametable);
        *length = *namelength;
    } else {
        *length = hdr->defsize - sizeof(s32);
    }
    return 0;
}
