#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef unsigned char u8; typedef short s16;
typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

struct Self {
    char p0[0x494];
    s32 init;           /* 0x494 */
    char p498[0x3C];
    s32 on3;            /* 0x4D4 */
    s32 alpha3;         /* 0x4D8 */
    s32 on13;           /* 0x4DC */
    s32 alpha13;        /* 0x4E0 */
    s32 trails;         /* 0x4E4 */
    V3 pos[2][50];      /* 0x4E8 */
    V3 end[2][50];      /* 0x998 */
    s32 r[2][50];       /* 0xE48 */
    s32 g[2][50];       /* 0xFD8 */
    s32 b[2][50];       /* 0x1168 */
};

extern s32 D_003FAA5C;

extern void FUN_00183178(struct Self *);
extern void FUN_00259670(void *, s32, V3 *);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_0018c398(BYREF(V3), BYREF(V3), f32, u8, u8, u8, s32, u8, u8, u8, s32);
extern void ScriptActor_v24(void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Vista do objeto deslocada de j linhas e i elementos: pos e end saem da mesma base. */
typedef struct Vista {
    char p0[0x4E8];
    V3 pos;
    char p1[0x998 - 0x4F4];
    V3 end;
} Vista;

/* Soma inteira com o indice antes da base: e o que da `addu indice,indice,base`. */
static inline Vista *vista(struct Self *s, s32 j, s32 i)
{
    return (Vista *)(i * 12 + (j * 600 + (__SIZE_TYPE__)s));
}

static inline void copy_ends(V3 *a, V3 *c, Vista *q)
{
    *a = q->pos;
    *c = q->end;
}

/* Efeitos ligados aos ossos 0xD, 3 e 2 e rastros 2x50. Nomes são hipóteses. */
void boss_FlyingHead_v24(struct Self *self)
{
    s32 i, j;
    V3 a, b, c;

    if (self->init == 0) {
        FUN_00183178(self);
        self->init = 1;
    }
    if (self->on13) {
        v3_set(&a, 0.0f, 0.0f, 0.0f);
        FUN_00259670(self, 0xD, &a);
        face_sprite_add(BYREF_ARG(a), 10.0f, 12000.0f, 0x1E, 0x1E, 0xFF, self->alpha13, D_003FAA5C, 0, 2);
    }
    if (self->on3) {
        v3_set(&a, 0.0f, 0.0f, 0.0f);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        FUN_00259670(self, 3, &a);
        FUN_00259670(self, 2, &b);
        face_sprite_add(BYREF_ARG(a), 10.0f, 8000.0f, 0x1E, 0x1E, 0xFF, self->alpha3, D_003FAA5C, 0, 2);
        face_sprite_add(BYREF_ARG(b), 10.0f, 8000.0f, 0x1E, 0x1E, 0xFF, self->alpha3, D_003FAA5C, 0, 2);
    }
    if (self->trails) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 50;) {
                s32 r = self->r[j][i];
                s32 g = self->g[j][i];
                s32 bl = self->b[j][i];

                copy_ends(&a, &c, vista(self, j, i));
                i++;
                FUN_0018c398(BYREF_ARG(a), BYREF_ARG(c), 1.0f, r, g, bl, 0x28, r, g, bl, 0x28);
            }
        }
    }
    ScriptActor_v24(self);
}
