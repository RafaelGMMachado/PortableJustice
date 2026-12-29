#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Fluxo de audio em reproducao (nomes sao hipoteses). */
typedef struct {
    s32 f00, f04;
    s32 total;    /* 0x08 */
    s32 done;     /* 0x0C */
    s32 f10, f14, f18;
    s32 error;    /* 0x1C */
} Stream;

extern Stream *D_003FBF1C;
extern f32 D_003F7F7C;
extern char D_003EBA10[];
extern void BinkSetVolume(Stream *, s32, s32);
extern s32 FUN_003583a8(Stream *);
extern void FUN_00357910(Stream *);
extern void FUN_00357f20(Stream *);
extern void FUN_00319c60(void);
extern void debug_print(s32, const char *, ...);

void FUN_00319ba8(void)
{
    if (D_003FBF1C != 0) {
        BinkSetVolume(D_003FBF1C, 0, (s32)(D_003F7F7C * 32768.0f));
        if (FUN_003583a8(D_003FBF1C) == 0) {
            FUN_00357910(D_003FBF1C);
            if (D_003FBF1C->done == D_003FBF1C->total) {
                FUN_00319c60();
            } else {
                FUN_00357f20(D_003FBF1C);
                if (D_003FBF1C->error != 0) {
                    debug_print(2, D_003EBA10);
                    FUN_00319c60();
                }
            }
        }
    }
}
