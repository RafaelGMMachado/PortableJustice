/* amx_NumPublics (Small/Pawn, amx.c); cabeçalho e AMX empacotados. */
typedef int s32; typedef short s16; typedef unsigned char u8;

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
} AmxHeader;

typedef struct __attribute__((packed)) {
    u8 *base;
} Amx;

s32 FUN_00323480(Amx *amx, s32 *number)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;

    *number = (unsigned)((hdr->natives - hdr->publics) / hdr->defsize);
    return 0;
}
