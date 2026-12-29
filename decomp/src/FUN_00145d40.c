/* Interrupção de vblank: liga a saída do GS, escolhe a imagem mais antiga ainda não mostrada da fila
   (a mesma da FUN_00147e60), acerta DISPFB/DISPLAY e sinaliza os dois semáforos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

#define GS64(a) (*(volatile u64 *)(__PTRDIFF_TYPE__)(a))
#define GS_PMODE    GS64(0x12000000)
#define GS_SMODE2   GS64(0x12000020)
#define GS_DISPFB1  GS64(0x12000070)
#define GS_DISPLAY1 GS64(0x12000080)
#define GS_DISPFB2  GS64(0x12000090)
#define GS_DISPLAY2 GS64(0x120000A0)
#define GS_CSR      GS64(0x12001000)

#ifdef __mips__
#define EE_SYNC() asm volatile("sync")
#define EE_EI() asm volatile("ei")
#else
#define EE_SYNC() ((void)0)
#define EE_EI() ((void)0)
#endif

typedef struct Slot { s32 busy; s32 list; s32 arg; s32 frame; } Slot;
typedef struct Queue {
    s32 open, color, mode, fC;
    s32 list;       /* 0x10 */
    s32 arg;
    Slot slot[2];   /* 0x18 */
    s32 shown;      /* 0x38 */
    s32 cur;
} Queue;

asm(".extern D_003F72B4, 4");
asm(".extern D_003F72E0, 4");
asm(".extern D_003F72E4, 1");
extern s32 D_003F72B4;
extern volatile s32 D_003F72E0;
extern volatile u8 D_003F72E4;
extern struct { s32 n; } D_003F7370;
extern s32 D_003FAA7C, D_003FAA80, D_003FAAA4, D_003FAAA8;
extern volatile Queue D_004D5B78;
extern s32 FUN_0031c5a0(void);
extern s32 iSignalSema(s32);

static inline void field_read(void)
{
    D_003F72E4 = (u8)(GS_CSR >> 13) & 1;
}

static inline void vblank_end(void)
{
    D_003F72E0++;
    iSignalSema(D_003FAAA4);
    iSignalSema(D_003FAAA8);
    EE_SYNC();
    EE_EI();
}

s32 display_on_vblank(s32 cause)
{
    s32 best, min, i, fb;

    if (D_003F72B4 != 0)
        GS_PMODE = 0;
    else
        GS_PMODE = 2;
    if (FUN_0031c5a0() != 0) {
        GS_SMODE2 = 3;
        if (D_003F7370.n & 1) GS_DISPFB2 = (D_003FAA7C >> 13) | 0x1400; else GS_DISPFB2 = (D_003FAA80 >> 13) | 0x1400;
        field_read();
        D_003F7370.n++;
        vblank_end();
        return 0;
    }
    best = -1;
    min = 0x7FFFFFFF;
    for (i = 0; i < 2; i++) {
        if (D_004D5B78.slot[i].frame > D_004D5B78.shown && D_004D5B78.slot[i].frame < min) {
            min = D_004D5B78.slot[i].frame;
            best = i;
        }
    }
    if (best != -1) {
        D_004D5B78.shown = min;
        D_004D5B78.cur = best;
        if (D_004D5B78.slot[best].list != 0) {
            GS_SMODE2 = 1;
            GS_DISPFB1 = (s64)((D_003FAA7C >> 13) | 0x1400) | ((s64)8 << 40);
            GS_DISPFB2 = (D_003FAA7C >> 13) | 0x1400;
            GS_DISPLAY1 = 0x1BE9FF0183227C;
            GS_DISPLAY2 = 0x1BE9FF0183227C;
        } else {
            GS_SMODE2 = 3;
            if (best) GS_DISPFB2 = (D_003FAA80 >> 13) | 0x1400; else GS_DISPFB2 = (D_003FAA7C >> 13) | 0x1400;
        }
    }
    field_read();
    vblank_end();
    return 0;
}
