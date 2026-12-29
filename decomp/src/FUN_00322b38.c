/* amx_Callback (Small/Pawn, amx.c); cabecalho e AMX empacotados. */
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

struct Amx;
typedef s32 (*AmxNative)(struct Amx *, s32 *);

typedef struct __attribute__((packed)) {
    AmxNative address;
    char name[20];
} AmxFuncStub;

typedef struct __attribute__((packed)) Amx {
    u8 *base;
    u8 pad4[0x10 - 4];
    s32 cip;                /* 0x10 */
    u8 pad14[0x74 - 0x14];
    s32 error;              /* 0x74 */
    u8 pad78[0x88 - 0x78];
    s32 sysreq_d;           /* 0x88 */
} Amx;

s32 FUN_00322b38(Amx *amx, s32 index, s32 *result, s32 *params)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;
    AmxFuncStub *func;
    AmxNative f;

    func = (AmxFuncStub *)((u8 *)hdr + (u32)hdr->natives + (u32)index * hdr->defsize);
    f = func->address;
    if (amx->sysreq_d != 0) {
        u8 *code = amx->base + (s32)hdr->cod + (s32)amx->cip - 4;

        if (*(s32 *)code == index) {
            *(s32 *)(code - 4) = amx->sysreq_d;
            *(AmxNative *)code = f;
        }
    }
    amx->error = 0;
    *result = f(amx, params);
    return amx->error;
}
