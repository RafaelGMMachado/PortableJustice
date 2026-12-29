/* Reinicia a câmera do jogo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6DF8, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Camera {
    char pad0[0x34];
    s32 mode;       /* 0x34 */
    s32 f38;        /* 0x38 */
    char pad3C[8];
    s32 f44;        /* 0x44 */
    s32 force;      /* 0x48 */
    s32 f4C;        /* 0x4C */
    s32 level;      /* 0x50 */
    s32 f54;        /* 0x54 */
    s32 f58;        /* 0x58 */
    char pad5C[0xC];
    s16 pitch[3];   /* 0x68 */
    s16 f6E;        /* 0x6E */
    char pad70[8];
    s16 f78;        /* 0x78 */
    char pad7A[6];
    f32 f80;        /* 0x80 */
    char pad84[4];
    f32 f88;        /* 0x88 */
    f32 f8C;        /* 0x8C */
    f32 f90;        /* 0x90 */
    f32 f94;        /* 0x94 */
    char pad98[8];
    f32 dist[3];    /* 0xA0 */
    f32 fAC;        /* 0xAC */
    f32 fB0;        /* 0xB0 */
    f32 fB4;        /* 0xB4 */
    f32 fB8;        /* 0xB8 */
    f32 fBC;        /* 0xBC */
    f32 fC0;        /* 0xC0 */
    f32 fC4;        /* 0xC4 */
    char padC8[4];
    f32 fCC;        /* 0xCC */
    f32 fD0;        /* 0xD0 */
    f32 fD4;        /* 0xD4 */
    f32 fD8;        /* 0xD8 */
    f32 fDC;        /* 0xDC */
    f32 fE0;        /* 0xE0 */
    char padE4[0xD];
    s8 leader;      /* 0xF1 */
    char padF2[2];
    s32 fF4;        /* 0xF4 */
    char padF8[0x20];
    s32 f118;       /* 0x118 */
    char pad11C[8];
    f32 f124;       /* 0x124 */
    char pad128[0xC];
    f32 f134;       /* 0x134 */
    char pad138[0x16];
    s8 f14E;        /* 0x14E */
    s8 f14F;        /* 0x14F */
    u8 f150;        /* 0x150 */
    char pad151[0xBF7];
    s8 fD48;        /* 0xD48 */
} Camera;

extern char D_003C9988[];
extern s32 D_003FABF4[1];
extern s32 D_003FABF0;
extern s32 D_003F6DF8;

extern void debug_print(s32, const char *, ...);
extern s32 FUN_0014fd40(void);
extern void FUN_00109db0(Camera *c, s32 v);
extern void FUN_00109db8(Camera *c, s32 v);
extern void FUN_00109dc0(Camera *c, f32 dist);
extern void effect_place_with_shake(Camera *c, V3 *dir, f32 x, f32 y, f32 z);

void FUN_001097c0(Camera *c, s32 full, s32 reset, s16 angle)
{
    debug_print(2, D_003C9988, full, reset);
    if (full) {
        c->f4C = 0;
        c->fD48 = 0;
        c->pitch[0] = 8000;
        c->pitch[1] = 10000;
        c->pitch[2] = 12000;
        c->dist[0] = 190.0f;
        c->dist[1] = 340.0f;
        c->dist[2] = 400.0f;
        c->fAC = 90.0f;
        c->fB0 = 60.0f;
        c->fB4 = 60.0f;
        c->fCC = 150.0f;
        c->fD0 = 40.0f;
        c->fD4 = 20.0f;
        c->fD8 = -20.0f;
        c->fDC = -25.0f;
        c->fE0 = -25.0f;
        c->f94 = -1.0f;
        if (FUN_0014fd40())
            c->mode = 11;
        else
            c->mode = 1;
    }
    if (reset) {
        c->level = 1;
        c->leader = -1;
        c->f54 = 0;
    }
    c->f124 = 0.0f;
    c->f44 = -1;
    c->f80 = 1.0f;
    c->f58 = 1;
    c->f38 = 0;
    c->f78 = angle;
    c->f90 = 0.0f;
    c->f88 = 0.0f;
    c->f8C = 0.0f;
    c->fB8 = 0.0f;
    c->fC0 = c->f124;
    c->fBC = c->f124;
    c->fC4 = c->f124;
    c->f134 = c->f124;
    c->f14E = 0;
    c->f14F = 0;
    c->f118 = 0;
    c->fF4 = 0;
    if (D_003FABF4[0] > 0)
        c->f150 = D_003FABF4[0];
    else
        c->f150 = D_003FABF0;
    FUN_00109db0(c, angle);
    c->f6E = c->pitch[c->level];
    FUN_00109db8(c, c->pitch[c->level]);
    FUN_00109dc0(c, c->dist[c->level]);
    effect_place_with_shake(c, 0, 0.0f, 0.0f, 0.0f);
    c->force = 1;
    D_003F6DF8 = 0;
}
