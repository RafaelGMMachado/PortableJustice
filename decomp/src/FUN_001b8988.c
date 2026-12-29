/* Atualiza as superficies de agua: desliga as que passaram de 200 tiques sem
   uso, pinga de vez em quando uma gota aleatoria na grade de alturas, simula
   (FUN_00100000) e depois costura as bordas com as superficies vizinhas. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

struct Water;

typedef struct Obj {
    s16 n0;                 /* 0x0: vizinho na direcao das colunas (-1: nenhum) */
    s16 pad2;
    s16 n1;                 /* 0x4: vizinho na direcao das linhas (-1: nenhum) */
    s16 pad6;
    struct Water *water;    /* 0x8 */
    s32 padC;
    u8 data[4];             /* 0x10 */
} Obj;

typedef struct Entry {
    Obj *obj;
    u8 pad[0x38];
} Entry;                    /* 0x3C */

struct Table {
    u8 pad[0x24];
    Entry *entries;
};

typedef struct Water {
    u8 pad0[0x50];
    s16 a[32][40];          /* 0x50 */
    s16 h[33][32];          /* 0xA50: a grade 32x32 comeca em h[1] */
    struct Table *table;    /* 0x1290 */
    s32 time;               /* 0x1294 */
    u8 pad1298[8];
    Obj **obj;              /* 0x12A0 */
    u8 pad12A4[0xC];
} Water;                    /* 0x12B0 */

asm(".extern D_003F853C, 4");
asm(".extern D_003F8544, 4");
asm(".extern D_003F8548, 4");
asm(".extern D_003F854C, 4");
asm(".extern D_003F8550, 4");
asm(".extern D_003FB178, 4");

extern s32 D_003F853C;
extern struct { Water *w; } D_003F8544;
extern f32 D_003F8548;
extern f32 D_003F854C;
extern s32 D_003F8550;
extern s32 D_003FB178;
extern s32 D_003F736C;
extern struct { u32 seed; } D_003F7278;

extern s32 game_is_paused(void);
extern void water_grid_step(void *, void *, void *);

static inline u32 rnd(u32 n)
{
    u32 s = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    D_003F7278.seed = s;
    return (s >> 16) % n;
}

static inline s32 irnd(s32 n)
{
    u32 s = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    D_003F7278.seed = s;
    return (s32) (s >> 16) % n;
}

static inline void splash(s32 i, s32 cx, s32 cy, f32 r, f32 strength)
{
    s32 x0 = (s32) ((f32) cx - r);
    s32 x1 = (s32) ((f32) cx + r + 1.0f);
    s32 y0 = (s32) ((f32) cy - r);
    s32 y1 = (s32) ((f32) cy + r + 1.0f);
    f32 r2 = r * r;
    f32 k;
    s32 x, y;

    if (x0 < 0) x0 = 0;
    if (x1 > 31) x1 = 31;
    if (y0 < 0) y0 = 0;
    if (y1 > 31) y1 = 31;
    k = strength / r2;

    for (x = x0; x <= x1; x++) {
        for (y = y0; y <= y1; y++) {
            f32 d = (f32) ((y - cy) * (y - cy) + (x - cx) * (x - cx));

            if (!(r2 < d)) {
                s32 v = (s32) (strength - d * k) + D_003F8544.w[i].h[x + 1][y];

                if (v > 0x7FFF) v = 0x7FFF;
                D_003F8544.w[i].h[x + 1][y] = v;
            }
        }
    }
}

static inline void copy_col(s16 (*dst)[40], s32 dc, s16 (*src)[40], s32 sc)
{
    s32 k;

    for (k = 0; k < 32; k++) {
        dst[k][dc] = src[k][sc];
    }
}

static inline void copy_step(s16 *dst, s16 *src, s32 step)
{
    s32 n;

    for (n = 31; n >= 0; n--) {
        *dst = *src;
        dst += step;
        src += step;
    }
}

static inline void col_a(s32 j, Obj *nb)
{
    s16 (*s)[40] = D_003F8544.w[j].a;
    s16 (*n)[40] = nb->water->a;

    copy_col(s, 0, n, 30);
    copy_col(n, 31, s, 1);
}

static inline void col_h(s32 j, Obj *nb)
{
    s16 *sp = D_003F8544.w[j].h[1];
    s16 *np = nb->water->h[1];
    copy_step(sp, np + 30, 32);
    copy_step(np + 31, sp + 1, 32);
}

static inline void row_a(s32 j, Obj *nb)
{
    s16 (*s)[40] = D_003F8544.w[j].a;
    s16 (*n)[40] = nb->water->a;

    copy_step(s[0], n[30], 1);
    copy_step(n[31], s[1], 1);
}

static inline void row_h(s32 j, Obj *nb)
{
    s16 (*s)[32] = D_003F8544.w[j].h + 1;
    s16 (*n)[32] = nb->water->h + 1;

    copy_step(s[0], n[30], 1);
    copy_step(n[31], s[1], 1);
}

static inline void simulate(Water *w)
{
    water_grid_step(w->a, w->h[1], (*w->obj)->data);
}

static inline Obj *entry(struct Table *t, s32 k)
{
    Entry *e = &t->entries[k];

    return e->obj;
}

void FUN_001b8988(void)
{
    s32 i;
    s32 j;

    if (game_is_paused() != 0) {
        return;
    }

    for (i = 0; i < D_003F853C; i++) {
        if (D_003F8544.w[i].obj == 0) {
            continue;
        }
        if (D_003F736C - D_003F8544.w[i].time >= 200) {
            (*D_003F8544.w[i].obj)->water = 0;
            D_003F8544.w[i].obj = 0;
        } else {
            if (D_003FB178-- < 0) {
                f32 str;
                s32 cy = rnd(20) + 6;
                s32 cx = rnd(20) + 6;

                str = D_003F8548;
                if (D_003F8550 == 0) {
                    D_003F8550 = 1;
                }
                D_003FB178 = irnd(D_003F8550);
                splash(i, cx, cy, D_003F854C, str);
            }
            simulate(&D_003F8544.w[i]);
        }
    }

    for (j = 0; j < D_003F853C; j++) {
        Obj *o;

        if (D_003F8544.w[j].obj == 0) {
            continue;
        }
        o = *D_003F8544.w[j].obj;
        if (o->n0 != -1) {
            Obj *nb = entry(D_003F8544.w[j].table, o->n0);

            if (nb->water != 0) {
                col_a(j, nb);
                col_h(j, nb);
            }
        }
        if (o->n1 != -1) {
            Obj *nb = entry(D_003F8544.w[j].table, o->n1);

            if (nb->water != 0) {
                row_a(j, nb);
                row_h(j, nb);
            }
        }
    }
}
