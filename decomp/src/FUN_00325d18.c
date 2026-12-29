/* amx_GetAddr (Small/Pawn, amx.c): converte um endereco do script em ponteiro. */
#include "../include/function_names.h"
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
    s32 stp;
} Amx;

s32 amx_GetAddr(Amx *amx, s32 amx_addr, s32 **phys_addr)
{
    AmxHeader *hdr = (AmxHeader *)amx->base;
    u8 *data = amx->data;

    if (data == 0)
        data = amx->base + hdr->dat;
    if ((amx_addr >= amx->hea && amx_addr < amx->stk) || amx_addr < 0 || amx_addr >= amx->stp) {
        *phys_addr = 0;
        return 5;
    }
    *phys_addr = (s32 *)(data + amx_addr);
    return 0;
}
