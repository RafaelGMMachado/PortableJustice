/* amx_GetPubVar (Small/Pawn, amx.c); cabecalho e AMX empacotados. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct __attribute__((packed)) {
    s32 size;
    s16 magic;
    u8 file_version;
    u8 amx_version;
    s16 flags;
    s16 defsize;
    s32 cod, dat, hea, stp, cip;
    s32 publics;
    s32 natives;
    s32 libraries;
    s32 pubvars;
    s32 tags;
} AmxHeader;

typedef struct __attribute__((packed)) { u8 *base; } Amx;
typedef struct __attribute__((packed)) { u32 address; char name[20]; } AmxFuncStub;
typedef struct __attribute__((packed)) { u32 address; u32 nameofs; } AmxFuncStubNT;

extern char *lib_strcpy(char *, const char *);

s32 FUN_003236e0(Amx *amx, s32 index, char *varname, s32 *amx_addr)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;
    AmxFuncStub *var;

    if (index >= (s32)(u32)((hdr->tags - hdr->pubvars) / hdr->defsize))
        return 20;
    var = (AmxFuncStub *)((u8 *)hdr + (u32)hdr->pubvars + (u32)index * hdr->defsize);
    lib_strcpy(varname, hdr->defsize == sizeof(AmxFuncStubNT)
                              ? (char *)hdr + ((AmxFuncStubNT *)var)->nameofs
                              : var->name);
    *amx_addr = var->address;
    return 0;
}
