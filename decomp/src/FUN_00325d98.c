/* amx_Allot (Small/Pawn, amx.c): reserva `cells` celulas no heap do script. */
typedef int s32; typedef unsigned char u8;

typedef struct __attribute__((packed)) {
    u8 pad00[0x10];
    s32 dat;
} AmxHeader;

typedef struct __attribute__((packed)) {
    u8 *base;
    u8 *data;
    u8 pad08[0x10];
    s32 hea;
    u8 pad1C[4];
    s32 stk;
} Amx;

s32 FUN_00325d98(Amx *amx, s32 cells, s32 *amx_addr, s32 **phys_addr)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;
    u8 *data = amx->data;

    if (data == 0)
        data = amx->base + hdr->dat;
    if (amx->stk - amx->hea - cells * sizeof(s32) < 0x40)
        return 0x10;
    *amx_addr = amx->hea;
    *phys_addr = (s32 *)(data + amx->hea);
    amx->hea += cells * sizeof(s32);
    return 0;
}
