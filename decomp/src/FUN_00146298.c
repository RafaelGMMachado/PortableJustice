/* Reinicia as VUs e os VIFs: FBRST, listas de inicialização pelos canais VIF1/VIF0, mascara os
   registradores e zera as constantes no fim da memória da VU1. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;

typedef struct { u32 *p, *tag; } Cursor;
#define EE32(a) (*(volatile u32 *)(__PTRDIFF_TYPE__)(a))
#define VU1MEM(a) (*(u32 *)(__PTRDIFF_TYPE__)(a))
#define VIF0_ERR EE32(0x10003820)
#define VIF1_ERR EE32(0x10003C20)

extern s32 D_003FAA90, D_003FAA94;
extern u8 D_003A0260[], D_0039FFE0[];
extern s32 FUN_0034a828(s32 chan, void *tag);
extern s32 FUN_0034a918(s32 chan, s32 mode, s32 timeout);
extern s32 FlushCache(s32 op);
extern s32 sceGsSyncPath(s32 a, s32 b);
extern s32 FUN_0034a3d0(s32 a);

static inline void set_fbrst(u32 v)
{
#ifdef __mips__
    __asm__("ctc2.ni %0,$vi28" : : "r"(v));
#endif
}

static inline void put(Cursor *k, u32 v)
{
    *k->p++ = v;
}

void vu_reset(void)
{
    Cursor k;

    set_fbrst(0x400);
    FUN_0034a828(D_003FAA94, D_003A0260);
    FUN_0034a918(D_003FAA94, 0, 0);
    FUN_0034a828(D_003FAA90, D_0039FFE0);
    FUN_0034a918(D_003FAA90, 0, 0);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    VIF0_ERR = 2;
    VIF1_ERR = 2;
    FUN_0034a3d0(0);
    FUN_0034a3d0(0);
    VU1MEM(0x1100FFB4) = 0x30AE4000;
    VU1MEM(0x1100FFB8) = 0x30BE4000;
    k.p = &VU1MEM(0x1100FF60);
    put(&k, 0x8000);
    put(&k, 0);
    put(&k, 0);
    put(&k, 0);
}
