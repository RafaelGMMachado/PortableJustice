/* amx_Init (Small/Pawn, amx.c); cabecalho e AMX empacotados. */
#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8;

typedef struct __attribute__((packed)) {
    s32 size;
    u16 magic;
    s8 file_version;
    s8 amx_version;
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
    u8 *data;
    void *callback;
    void *debug;
    s32 cip, frm, hea, hlw, stk, stp;
    s32 flags;
    s32 curline;
    s32 curfile;
} Amx;

void FUN_00322b30(u32 *v);
void FUN_00322b28(u16 *v);
void FUN_00322f70(u8 *code, s32 codesize, s32 memsize);
void amx_BrowseRelocate(Amx *amx);
void FUN_00322b38(void);
void func_00322C08(void);

s32 FUN_003230d0(Amx *amx, void *program)
{
    AmxHeader *hdr;

    if ((amx->flags & 0x8000) != 0) {
        return 0x16;
    }
    hdr = (AmxHeader *)program;
    if (hdr->magic != 0xF1E0) {
        return 0x11;
    }
    if (hdr->file_version < 6 || hdr->amx_version >= 8) {
        return 0x12;
    }
    if ((u16)hdr->defsize != 24 && (u16)hdr->defsize != 8) {
        return 0x11;
    }
    if ((u16)hdr->defsize == 8) {
        u16 *namelength;

        FUN_00322b30((u32 *)((u8 *)program + 0x34));
        namelength = (u16 *)((u8 *)program + hdr->nametable);
        FUN_00322b28(namelength);
        if (*namelength > 31) {
            return 0x11;
        }
    }
    if (hdr->stp <= 0) {
        return 0x11;
    }
    if ((hdr->flags & 4) != 0) {
        FUN_00322f70((u8 *)program + hdr->cod, hdr->size - hdr->cod, hdr->hea - hdr->cod);
    }
    amx->base = (u8 *)program;
    *(s32 *)(amx->base + hdr->stp - 4) = 0;
    amx->hlw = hdr->hea - hdr->dat;
    amx->stp = hdr->stp - hdr->dat - 4;
    amx->hea = amx->hlw;
    amx->stk = amx->stp;
    if (amx->callback == 0) {
        amx->callback = (void *)FUN_00322b38;
    }
    if (amx->debug == 0) {
        amx->debug = (void *)func_00322C08;
    }
    amx->curline = 0;
    amx->curfile = 0;
    amx->data = 0;
    amx_BrowseRelocate(amx);
    return 0;
}
