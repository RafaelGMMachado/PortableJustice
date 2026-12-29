/* FUN_0030ca50: passo de um emissor; se o jogador mais proximo estiver a menos de 140,
 * cria um clarao de tamanho oscilante na propria posicao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
struct Obj {
    char *vt;
    char p4[0x98];
    s32 busy;               /* 0x9C */
    char pA0[8];
    s32 wait;               /* 0xA8 */
    s32 off;                /* 0xAC */
};

struct Tab { char p0[0x6C]; Obj *f6C; char p70[0x48]; };   /* 0xB8 por jogador */

extern float sqrtf(float);
extern void FUN_00256c10(Obj *, s32, s32, s32);
extern s32 FUN_001ccca8(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001894d0(V3 *, Obj *, s32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern struct { s32 v; } D_003F736C;
extern struct { s32 v; } D_003FAA5C;
extern struct Tab D_006C2D60[];

static inline void *vcall(Obj *o, s32 off)
{
    VEnt *e = (VEnt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V3 *get_pos(Obj *o)
{
    return (V3 *)vcall(o, 8);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void boss_WMLeaderFusionGeneratorTrigger_v24(Obj *self)
{
    V3 d;
    V3 *p;
    V3 *q;
    Obj *o;
    f32 d0;
    f32 d1;
    f32 dist;
    f32 s;

    FUN_00256c10(self, 0, 1, 1);
    vcall((Obj *)vcall(self, 0x150), 0x38);
    if (self->wait > 0)
        return;
    if (self->busy != 0)
        return;
    if (self->off != 0)
        return;
    p = get_pos(D_006C2D60[0].f6C);
    q = get_pos(self);
    v3_sub(&d, p, q);
    d0 = d.x * d.x + d.y * d.y;
    p = get_pos(D_006C2D60[1].f6C);
    q = get_pos(self);
    v3_sub(&d, p, q);
    d1 = d.x * d.x + d.y * d.y;
    o = D_006C2D60[0].f6C;
    if (FUN_001ccca8(0) || d1 < d0)
        o = D_006C2D60[1].f6C;
    p = get_pos(o);
    q = get_pos(self);
    v3_sub(&d, p, q);
    dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    s = FUN_00142d50(D_003F736C.v * 0x1110) * 0.5f + 0.5f;
    if (dist < 140.0f) {
        FUN_001894d0(&d, self, 0);
        face_sprite_add(&d, 10.0f, s * 4000.0f + 4000.0f, 0x40, 0x80, 0xC8, 0xFF, D_003FAA5C.v, 0, 6);
    }
}
