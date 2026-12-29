/* FUN_001733d8: cor RGB da iluminação num ponto (luzes próximas + ambiente). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Light {
    char p0[9];
    s8 on;              /* 0x09 */
    s16 r, g, b;        /* 0x0A */
    char p10[0xC];
    f32 radius;         /* 0x1C */
    f32 power;          /* 0x20 */
    char p24[0xC];
    V3 pos;             /* 0x30 */
} Light;

typedef struct Ambient {
    char p0[8];
    f32 sun;            /* 0x08 */
    char pC[0x20];
    u8 sunColor[4];     /* 0x2C */
    u8 color[4];        /* 0x30 */
} Ambient;

extern Ambient D_00576068;
extern void *D_003F7368;

extern void FUN_00172090(V3 *, Light **, s32);
extern f32 sqrtf(f32);
extern f32 visibility_at(void *, V3 *);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 clamp(f32 x, f32 lo, f32 hi)
{
    return fmin_s(fmax_s(x, lo), hi);
}

u32 FUN_001733d8(V3 *at)
{
    V3 pos = *at;
    Light *list[32];
    f32 red, green, blue;
    f32 sun;
    s32 i;
    Ambient *amb;
    V3 *p = &pos;

    blue = red = green = 0.0f;
    FUN_00172090(p, list, 32);
    for (i = 0; list[i]; i++) {
        Light *l = list[i];

        if (l->on) {
            V3 *lp = &l->pos;
            V3 d;
            f32 dist2, inv, k;

            v3_sub(&d, lp, p);
            dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
            inv = 1.0f / sqrtf(dist2);
            k = (l->radius * l->radius - dist2) * l->power;
            if (!l->on)
                k *= 0.25f;
            k *= d.z * inv;
            k = fmax_s(k, 0.0f);
            k = fmin_s(k, 1.0f);
            red += l->r * k;
            green += l->g * k;
            blue += l->b * k;
        }
    }
    amb = &D_00576068;
    sun = amb->sun;
    if (D_003F7368)
        sun *= visibility_at(D_003F7368, p);
    sun = fmax_s(sun, 0.0f);
    red += amb->sunColor[0] * sun;
    green += amb->sunColor[1] * sun;
    blue += amb->sunColor[2] * sun;
    red += amb->color[0];
    green += amb->color[1];
    blue += amb->color[2];
    red = clamp(red, 0.0f, 255.0f);
    green = clamp(green, 0.0f, 255.0f);
    blue = clamp(blue, 0.0f, 255.0f);
    return (s32)red | ((s32)green << 8) | ((s32)blue << 16);
}
