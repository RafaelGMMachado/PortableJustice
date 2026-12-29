/* Manda ao processador de som os bits de tocar (0x15xx) e parar (0x16xx) pendentes e a lista de comandos
   acumulada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Bits { s32 v[2]; } Bits;
typedef struct Cmd { s16 a; s16 b; s32 c; } Cmd;

asm(".extern D_003F7FAC, 4");
asm(".extern D_003F7FA8, 4");
extern Bits D_003FB088, D_003FB090;
extern Cmd D_00699CC0[];
extern s32 D_003F7FAC, D_003F7FA8;
extern char D_003D3020[];

extern void FUN_001a0c90(s32, s32, s32);
extern void FlushCache(s32);
extern s32 iop_copy_memory(Cmd *, s32, s32, s32);
extern s32 sceSdRemote(s32, s32, ...);
extern void debug_print(s32, const char *, ...);

void sound_flush_voices(void)
{
    s32 i, j;

    D_003FB088.v[0] &= ~D_003FB090.v[0];
    D_003FB088.v[1] &= ~D_003FB090.v[1];
    for (i = 0; i < 2; i++) {
        if (D_003FB088.v[i]) {
            FUN_001a0c90(2, i | 0x1500, D_003FB088.v[i]);
            D_003FB088.v[i] = 0;
        }
    }
    for (j = 0; j < 2; j++) {
        if (D_003FB090.v[j]) {
            FUN_001a0c90(2, j | 0x1600, D_003FB090.v[j]);
            D_003FB090.v[j] = 0;
        }
    }
    if (D_003F7FAC) {
        FlushCache(0);
        if (iop_copy_memory(D_00699CC0, D_003F7FA8, D_003F7FAC * 8, 1) == -1)
            debug_print(8, D_003D3020);
        sceSdRemote(1, 0x80B0, D_003F7FA8, 0, D_003F7FAC);
        D_003F7FAC = 0;
    }
}
