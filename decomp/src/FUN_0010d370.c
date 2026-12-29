/* FUN_0010d370: atualiza o objeto que segue um ponto (D_006BC8F0): refaz o angulo e a inclinacao a partir
 * de uma posicao-alvo composta por tres eixos. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Slot {   /* 0x28 bytes, a partir de +0x190 do objeto */
    V3 v190;
    s16 h19C;
    s16 h19E;
    s16 h1A0;
    s8 c1A2[3];
    s8 c1A5;
    char p1A6[0x12];
} Slot;

typedef struct Obj {
    char p0[0x18];
    V3 pos;
    char p24[0x16C];
    Slot slot[1];       /* +0x190 (indexado por D49 em passos de 0x28) */
} Obj;

extern V3 D_006BC8F0;
extern s32 camera_find_target(Obj *, V3 *);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern f32 FUN_00142db0(V3 *, V3 *, V3 *);
extern void FUN_00109db0(Obj *, s16);
extern void FUN_00109db8(Obj *, s32);
extern void effect_place_with_shake(Obj *, V3 *, f32, f32, f32);
extern f32 lib_acosf(f32);
extern float sqrtf(float);

#define F(o, off, T) (*(T *)((char *)(o) + (off)))
#define SLOT(o) ((Slot *)((char *)(o) + F(o, 0xD49, s8) * 0x28 + 0x190))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}
static inline void v3_normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
}
static inline V3 v3_cross(V3 *a, V3 *b)
{
    V3 r;

    v3_set(&r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
    return r;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

void FUN_0010d370(Obj *self)
{
    V3 u, w, ax, acc, d;
    V3 *p;
    s32 k;
    f32 len, ang;

    if (F(self, 0x14E, s8) == 0) {
        if (!camera_find_target(self, &self->pos))
            return;
    }
    if (F(self, 0x14E, s8) > 0)
        F(self, 0x14E, s8) = F(self, 0x14E, s8) - 1;
    v3_set(&u, 0.0f, 0.0f, 0.0f);
    v3_set(&w, 0.0f, 0.0f, 0.0f);
    v3_set(&ax, 0.0f, 0.0f, 1.0f);
    v3_set(&acc, 0.0f, 0.0f, 0.0f);
    v3_set(&d, 0.0f, 0.0f, 0.0f);
    u.x = FUN_00142c98(self->slot[F(self, 0xD49, s8)].h1A0);
    u.y = FUN_00142d50(self->slot[F(self, 0xD49, s8)].h1A0);
    u.z = 0.0f;
    v3_normalize(&u);
    w = v3_cross(&u, &ax);
    v3_normalize(&w);
    acc = SLOT(self)->v190;
    for (k = 0; k < 3; k++) {
        if (!(((SLOT(self)->c1A5 >> k) ^ 1) & 1)) {
            p = 0;
            switch (k) {
            case 0: p = &w; break;
            case 1: p = &u; break;
            case 2: p = &ax; break;
            }
            {
                f32 dist = FUN_00142db0(&self->slot[(s8)F(self, 0xD49, u8)].v190, p, &self->pos);
                V3 t;

                dist = dist - (f32)self->slot[F(self, 0xD49, s8)].c1A2[k] * 12.0f;
                v3_set(&t, p->x * dist, p->y * dist, p->z * dist);
                v3_set(&acc, acc.x + t.x, acc.y + t.y, acc.z + t.z);
            }
        }
    }
    v3_sub(&d, &self->pos, &acc);
    len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    v3_scale(&d, 1.0f / len);
    FUN_00109db0(self, FUN_00142d70(d.x, d.y));
    ang = lib_acosf((acc.z - F(self, 0x20, f32)) / len);
    ang = ang * 57.2948f;
    ang = 16384.0f - ang / 90.0f * 16384.0f;
    if (ang < (f32)self->slot[F(self, 0xD49, s8)].h19C)
        ang = (f32)self->slot[F(self, 0xD49, s8)].h19C;
    if ((f32)self->slot[F(self, 0xD49, s8)].h19E < ang)
        ang = (f32)self->slot[F(self, 0xD49, s8)].h19E;
    FUN_00109db8(self, (s32)ang);
    v3_set(&D_006BC8F0, D_006BC8F0.x + (acc.x - D_006BC8F0.x) * 0.050000004f,
           D_006BC8F0.y + (acc.y - D_006BC8F0.y) * 0.050000004f, D_006BC8F0.z + (acc.z - D_006BC8F0.z) * 0.050000004f);
    effect_place_with_shake(self, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
}
