#include "../include/function_names.h"
typedef unsigned int u32;

/* BINKREALTIME (hipótese pelos usos). */
typedef struct {
    u32 frameNum;           /* 0x00 */
    u32 frameRate, frameRateDiv;
    u32 frames;             /* 0x0C */
    u32 framesTime;         /* 0x10 */
    u32 videoTime;          /* 0x14 */
    u32 audioTime;          /* 0x18 */
    u32 readTime;           /* 0x1C */
    u32 f20, f24;
    u32 blitTime;           /* 0x28 */
    u32 bufSize;            /* 0x2C */
    u32 bufUsed;            /* 0x30 */
    u32 f34;                /* 0x34 */
    u32 f38;
} BinkRealtime;

asm(".extern D_003F9E7C, 4");
extern u32 D_003F9E7C;
extern char D_003EB8A0[];
extern void FUN_00358768(void *, BinkRealtime *, u32);
extern int debug_print(int, char *, ...);

/* A cada 32 quadros, mostra as estatísticas do vídeo. */
void FUN_00319368(void *bink)
{
    BinkRealtime rt;
    u32 fps;

    FUN_00358768(bink, &rt, 0);
    fps = rt.frames * 10000 / rt.framesTime;
    if ((D_003F9E7C++ & 31) == 0) {
        debug_print(2, D_003EB8A0, rt.frameNum, fps / 10, fps % 10, rt.f34,
                     rt.videoTime * 100 / rt.framesTime, rt.audioTime * 100 / rt.framesTime,
                     rt.blitTime * 100 / rt.framesTime, rt.readTime * 100 / rt.framesTime,
                     (rt.bufUsed + 1) * 100 / (rt.bufSize + 1));
    }
}
