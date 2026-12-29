/* Abre um filme: limpa a tela, libera memoria, prepara o som e abre o arquivo. Devolve 1 se abriu. */
#include "../include/function_names.h"
asm(".extern D_003F9E70, 4");
asm(".extern D_003F9E74, 4");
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

extern struct { Bink *p; } D_003FBF18;
extern s32 D_003FBF10, D_003FBF20;
extern struct { s32 v; } D_003FBF0C;
/* retangulo do filme na tela */
extern struct { s32 v; } D_003FBF24, D_003FBF28, D_003FBF2C, D_003FBF30;
extern void *D_003FBF14;
extern s32 D_003F9E70, D_003F9E74, D_003FAA70;
extern char D_003EB908[], D_003EB918[], D_003EB938[], D_003EB958[], D_003EB970[], D_003EB998[], D_003F9E80[];
extern u8 D_003F5A81[];
extern u8 D_006D01B0[];
extern void func_00364398(void);
extern void FUN_001a5510(void);
extern void FUN_00147c78(s32);
extern void FUN_00147710(void);
extern s32 FUN_00148cd8(void);
extern void display_end_frame(s32, s32);
extern void FUN_00147c80(u32, s32);
extern s32 FUN_001767c8(void);
extern void FUN_00176878(s32);
extern void world_textures_stream(s32);
extern void FUN_001b36c0(void);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern void *FUN_0017b478(s32, const char *);
extern s32 FUN_00360568(s32, s32, s32, s32);
extern void FUN_003614b0(s32, s32, s32, s32, s32);
extern void FUN_00358cc0(void (*)(void), s32);
extern char *lib_strcpy(char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);
extern Bink *FUN_00355fb0(const char *, u32);
extern void FUN_00350a48(const char *, ...);
extern char *FUN_00358bd0(void);
extern void FUN_00319a40(s32);
extern void FUN_00318a10(void *, s32, s32);

static inline s32 to_upper(s32 c)
{
    return (D_003F5A81[c] & 2) ? c - 0x20 : c;
}

static inline char *str(char *s)
{
    return s;
}

s32 movie_open(const char *name)
{
    char path[0x100];
    char upper[0x100];
    char *p;
    char *q, *r;
    s32 k;
    s32 fade;
    s32 i;

    FUN_001a5510();
    FUN_00147c78(4);
    FUN_00147710();
    FUN_00147710();
    FUN_00147710();
    FUN_00147710();
    fade = FUN_00148cd8();
    if (fade)
        display_end_frame(0, 0);
    for (i = 0; i < 5; i++) {
        FUN_00147c80(0x80000000, 0);
        display_end_frame(0, 0);
    }
    if (fade)
        FUN_00147c80(0x80000000, 0);
    while (FUN_001767c8()) {
        FUN_00176878(0);
        world_textures_stream(-1);
    }
    FUN_001b36c0();
    D_003FBF14 = FUN_0017b478(screen_width() * FUN_0031c488() * 4, D_003EB908);
    if (FUN_00360568(1, -1, D_003FBF10, 2)) {
        FUN_003614b0(1, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF);
        FUN_00358cc0(func_00364398, 1);
        p = upper;
        lib_strcpy(p, name);
        q = p;
        for (k = 0; (p = q)[k]; k++) {
            q[k] = to_upper(p[k]);
            p = upper;
        }
        p = upper;
        lib_sprintf(path, D_003EB918, p);
        D_003FBF18.p = FUN_00355fb0(path, 0x4000);
        if (D_003FBF18.p == 0) {
            lib_sprintf(path, D_003EB938, p);
            D_003FBF18.p = FUN_00355fb0(path, 0x4000);
            if (D_003FBF18.p == 0) {
                FUN_00350a48(D_003EB958, p);
                FUN_00350a48(D_003EB970);
                if (D_003FBF18.p == 0) {
                    FUN_00350a48(D_003EB998, path);
                    FUN_00350a48(D_003F9E80, FUN_00358bd0());
                    FUN_00319a40(1);
                    return 0;
                }
            }
        }
    }
    D_003FBF0C.v = 1;
    FUN_00318a10(D_006D01B0, D_003FBF18.p->width, D_003FBF18.p->height);
    D_003FBF28.v = 0;
    D_003FBF24.v = 0;
    D_003FBF2C.v = D_003FBF18.p->width;
    D_003FBF30.v = D_003FBF18.p->height;
    if (D_003FBF18.p->rate >= 50 && D_003FBF18.p->rate <= 60)
        D_003F9E70 = 1;
    else
        D_003F9E70 = 0;
    D_003F9E74 = 1;
    D_003FBF20 = D_003FAA70 >> 8;
    return 1;
}
