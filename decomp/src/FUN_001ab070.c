/* Largura total de um texto de HUD do heroi: rotulo, valor e os icones 2..7. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned char u8;
typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct { s32 w[4]; } Str;

typedef struct { s16 delta; s16 pad; f32 (*fn)(void *self, Str *a, Str *b, Str *c); } Slot;
typedef struct { u8 pad00[0x50]; Slot measure; } SysVtbl;
typedef struct { SysVtbl *vtbl; } Sys;

typedef struct {
    s32 player;             /* 0x00 */
    s8 kind;                /* 0x04 */
    u8 pad05[0x1F];
    f32 scale;              /* 0x24 */
    u8 pad28[0x90];
} Hero;                     /* 0xB8 */

extern Hero D_006C2D60[2];
extern const char *D_003A6400[];
extern const char *D_003A6828[];
extern const char *D_003A68E8[];
extern const char *D_003A9DE8[];
extern char D_003D4B10[];
extern char D_003D4B30[];
extern char D_003F8250[];
extern s64 D_003F8258[];
extern Sys *D_003F7540;
extern void gads_manager_create(void);
extern void string_key_make(Str *str, const char *text);
extern void lib_memset(void *dst, s32 c, s32 n);
extern void lib_strcat(char *dst, const char *src);
extern f32 FUN_001ac7d0(s32 player, s32 arg, s32 icon, char *text);

static inline Sys *sys_get(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline f32 measure(const char *a, const char *b, const char *c)
{
    Sys *sys = sys_get();
    Slot *e = &sys->vtbl->measure;
    void *self = (u8 *)sys + e->delta;
    Str sa, sb, sc;

    string_key_make(&sa, a);
    string_key_make(&sb, b);
    string_key_make(&sc, c);
    return e->fn(self, &sa, &sb, &sc);
}

f32 FUN_001ab070(s32 player, s32 arg, s32 count)
{
    Hero *hero = &D_006C2D60[0];
    const char *sep;
    f32 unit, width;

    if (hero->player != player)
        hero = &D_006C2D60[1];
    unit = measure(D_003D4B10, D_003A68E8[hero->kind], D_003A6828[player]);
    sep = D_003F8250;
    width = measure(D_003D4B30, sep, D_003A9DE8[count]);
    if (count > 0) {
        f32 icons = 0.0f;
        s32 i;

        for (i = 2; i < 8; i++) {
            char buf[32];

            lib_memset(buf, 0, 32);
            *(s64 *)buf = D_003F8258[0];
            lib_strcat(buf, D_003A6400[i]);
            lib_strcat(buf, sep);
            icons += FUN_001ac7d0(player, arg, (u8)i, buf);
        }
        if (icons > 0.0f)
            width += icons;
    }
    return unit * width * hero->scale;
}
