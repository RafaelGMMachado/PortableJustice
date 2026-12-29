/* amx_GetNative (Small/Pawn, amx.c): copia o nome da native de índice `index`. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;

#define PACKED __attribute__((packed))

typedef struct {
    unsigned char *base PACKED;
} PACKED AMX;

typedef struct {
    s32 size PACKED;
    unsigned short magic PACKED;
    char file_version;
    char amx_version;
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
} PACKED AMX_HEADER;

typedef struct {
    s32 address PACKED;
    s32 nameofs PACKED;
} PACKED AMX_FUNCSTUB;

extern char *lib_strcpy(char *dst, const char *src); /* strcpy */

#define AMX_ERR_NONE 0
#define AMX_ERR_INDEX 20
#define NUMENTRIES(hdr) ((s32)(((hdr)->libraries - (hdr)->natives) / (hdr)->defsize))

s32 amx_GetNative(AMX *amx, s32 index, char *funcname)
{
    AMX_HEADER *hdr;
    AMX_FUNCSTUB *func;

    hdr = (AMX_HEADER *)amx->base;
    if (index >= NUMENTRIES(hdr))
        return AMX_ERR_INDEX;

    func = (AMX_FUNCSTUB *)(amx->base + hdr->natives + index * hdr->defsize);
    lib_strcpy(funcname, hdr->defsize == sizeof(AMX_FUNCSTUB)
                              ? (char *)amx->base + func->nameofs
                              : (char *)&func->nameofs);
    return AMX_ERR_NONE;
}
