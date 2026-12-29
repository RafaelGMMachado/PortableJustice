#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Abre as portas de controle: a vaga 0 e as vagas 1 a 4 do multitap (libpad; nomes sao hipoteses). */
extern u8 D_006D0700[2][5][0x100];
extern s32 FUN_0034a9f8(s32);
extern s32 FUN_0034ada8(s32 port, s32 slot, void *buf);

void pad_open_ports(void)
{
    s32 port, slot;

    FUN_0034a9f8(0);
    for (slot = 0; slot < 2; slot++)
        FUN_0034ada8(slot, 0, D_006D0700[slot][0]);
    for (port = 0; port < 2; port++)
        for (slot = 1; slot < 5; slot++)
            FUN_0034ada8(port, slot, D_006D0700[port][slot]);
}
