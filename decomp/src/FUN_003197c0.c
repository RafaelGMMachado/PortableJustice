/* Mostra o proximo quadro do filme; no fim (sem repeticao) ou em erro de leitura, fecha. */
#include "../include/function_names.h"
asm(".extern D_003F9E70, 4");
asm(".extern D_003F9E74, 4");
asm(".extern D_003F9E78, 4");
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Filme aberto (biblioteca Bink; nomes sao hipoteses). */
typedef struct Bink {
    s32 width;      /* 0x00 */
    s32 height;     /* 0x04 */
    u32 frames;     /* 0x08 */
    u32 frame;      /* 0x0C */
    u32 f10;
    u32 rate;       /* 0x14 */
    u32 f18;
    s32 error;      /* 0x1C */
} Bink;

typedef struct Tag { u16 qwc; u8 pad; u8 id; u32 addr; u32 vif[2]; } Tag;

extern Bink *D_003FBF18;
extern void *D_003FBF14;
extern s32 D_003FBF20;
extern s32 D_003F9E70, D_003F9E74, D_003F7370;
extern volatile s32 D_003F9E78;
extern char D_003EB9D0[], D_003EBA10[];
extern u8 D_006CE9B0[], D_006D01B0[];
extern s32 FUN_003583a8(Bink *);
extern void FUN_00357910(Bink *);
extern void FUN_00357f20(Bink *);
extern s32 FUN_003191a8(Bink *, void *, void *);
extern void FUN_00318b70(Tag **, void *, s32, void *);
extern void FUN_00318e20(Tag **, void *, s32, s32, s32, s32, s32);
extern void FUN_00319368(Bink *);
extern void sceGsSyncPath(s32, s32);
extern void *FUN_0034a540(s32);
extern void FUN_0034a828(void *, void *);
extern void FUN_00319a40(s32);
extern void debug_print(s32, const char *, ...);

#ifdef __mips__
/* canal DMA 2 (GIF): espera a transferencia terminar */
#define WAIT_GIF() while (*(volatile u32 *)(__PTRDIFF_TYPE__)0x1000A000 & 0x100) { }
/* endereco sem cache */
#define UNCACHED(p) ((Tag *)((__PTRDIFF_TYPE__)(p) | 0x20000000))
#else
#define WAIT_GIF()
#define UNCACHED(p) ((Tag *)(p))
#endif

void movie_show_frame(s32 unused, s32 loop)
{
    Tag *pkt;
    s32 again = 0;
    s32 failed = 0;
    s32 repeat;

    while (FUN_003583a8(D_003FBF18) == 0 || again) {
        if (!failed)
            D_003F9E74++;
        again = 0;
        failed = 0;
        repeat = 0;
        if (D_003F9E70 == 0)
            repeat = (D_003F9E74 & 1) ^ 1;
        if (!repeat) {
            FUN_00357910(D_003FBF18);
            if (D_003FBF18->frame >= D_003FBF18->frames - 1 && !loop) {
                FUN_00319a40(0);
                return;
            }
        }
        WAIT_GIF();
        if (repeat || !FUN_003191a8(D_003FBF18, D_006D01B0, D_003FBF14)) {
            s32 h;
            while (D_003F9E78) { }
            pkt = UNCACHED(D_006CE9B0);
            FUN_00318b70(&pkt, D_006D01B0, D_003FBF20, D_003FBF14);
            h = D_003FBF18->height;
            if (D_003F9E70)
                h = h * 2;
            FUN_00318e20(&pkt, D_006D01B0, D_003FBF20, (u32)-D_003FBF18->width >> 1, 0x70 - h / 2,
                         D_003FBF18->width * 2, h);
            pkt->id = 0x70;
            pkt->addr = 0;
            pkt->qwc = 0;
            pkt++;
            FUN_0034a828(FUN_0034a540(2), D_006CE9B0);
        } else {
            debug_print(2, D_003EB9D0, D_003F7370);
            failed = 1;
            again = 1;
        }
        if (!repeat) {
            FUN_00357f20(D_003FBF18);
            if (D_003FBF18->error) {
                debug_print(2, D_003EBA10);
                FUN_00319a40(0);
                return;
            }
        }
        if (!again)
            break;
    }
    FUN_00319368(D_003FBF18);
    sceGsSyncPath(0, 0);
}
