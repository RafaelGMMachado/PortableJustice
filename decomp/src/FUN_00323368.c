#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

/* amx_NumNatives (Small/Pawn, amx.c); cabeçalho e AMX empacotados. */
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

s32 amx_NumNatives(Amx *amx, s32 *number)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;

    *number = (unsigned)((hdr->libraries - hdr->natives) / hdr->defsize);
    return 0;
}
