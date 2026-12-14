/* amx_NumTags (Small/Pawn, amx.c); cabecalho e AMX empacotados. */
typedef int s32; typedef short s16; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;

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

s32 FUN_00323890(Amx *amx, s32 *number)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;

    if (hdr->file_version < 5) {
        *number = 0;
        return 0x12;
    }
    if (hdr->file_version < 7)
        *number = (hdr->cod - hdr->tags) / hdr->defsize;
    else
        *number = (hdr->nametable - hdr->tags) / hdr->defsize;
    return 0;
}
