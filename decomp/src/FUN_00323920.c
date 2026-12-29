/* amx_GetTag (Small/Pawn, amx.c); cabecalho e AMX empacotados. */
#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef unsigned char u8; typedef signed char s8;

typedef struct __attribute__((packed)) {
    s32 size;
    s16 magic;
    s8 file_version;
    u8 amx_version;
    s16 flags;
    s16 defsize;
    s32 cod, dat, hea, stp, cip;
    s32 publics;
    s32 natives;
    s32 libraries;
    s32 pubvars;
    s32 tags;
    s32 nametable;
} AmxHeader;

typedef struct __attribute__((packed)) {
    u8 *base;
} Amx;

typedef struct __attribute__((packed)) { u32 address; char name[20]; } FuncStub;
typedef struct __attribute__((packed)) { u32 address; u32 nameofs; } FuncStubNt;
extern char *lib_strcpy(char *dst, const char *src);

s32 FUN_00323920(Amx *amx, s32 index, char *tagname, u32 *tag_id)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;
    FuncStub *tag;

    if (hdr->file_version < 5) {
        *tagname = 0;
        *tag_id = 0;
        return 0x12;
    }
    if (hdr->file_version < 7) {
        if (index >= (hdr->cod - hdr->tags) / hdr->defsize)
            return 0x14;
    } else {
        if (index >= (hdr->nametable - hdr->tags) / hdr->defsize)
            return 0x14;
    }
    tag = (FuncStub *)((u8 *)hdr + hdr->tags + index * hdr->defsize);
    lib_strcpy(tagname, ((u16)hdr->defsize == sizeof(FuncStubNt)) ? (char *)hdr + ((FuncStubNt *)tag)->nameofs : tag->name);
    *tag_id = tag->address;
    return 0;
}
