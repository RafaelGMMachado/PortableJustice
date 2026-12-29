/* FUN_0025a3e8: solta uma peça com física a partir do objeto (irmã da FUN_0025aba8). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad04[0x28];
    char *name;     /* 0x2C */
} Obj;

typedef Obj *(*PFO)(void *);
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Piece {
    VEnt *vt;
    char pad04[0xF0];
    f32 fF4;
    f32 fF8;
    char padFC[0x8C];
    f32 f188;
} Piece;
typedef V3 *(*PFV)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVR)(V3 *, void *);
typedef s32 (*PFIP)(void *, void *);
typedef s32 (*PFI)(void *);
typedef void (*PFS)(void *, s32);
extern u32 D_003F7278;

extern void *FUN_0017b380(s32 size);
extern Piece *PhProp_construct_0029dfd8(void *mem, V3 *pos, s32 yaw, Obj *model, Obj *tbl, char *group, char *mesh, char *tex, s64 mask, s32 flags, f32 scale, s32 last);
extern void FUN_0029e7b0(Piece *, s32);
extern void FUN_0029d0b8(Piece *, s32);
extern void FUN_0029d108(Piece *, s32);
extern void *EffectFrozen_type(void);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFI)e->f)((char *)o + e->d);
}

static inline V3 *vpos(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFV)e->f)((char *)o + e->d);
}

static inline f32 vflt(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFF)e->f)((char *)o + e->d);
}

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 srnd(void) { return irand() * (1.0f / 65536.0f) * 2.0f - 1.0f; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void rnd_ball(V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(r, srnd(), srnd(), srnd());
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
}

static inline void cp(V3 *d, const V3 *s) { *d = *s; }

static inline s32 boot(Obj *o)
{
    VEnt *e = &o->vt[4];
    char *self = (char *)o + e->d;
    return ((PFIP)e->f)(self, EffectFrozen_type());
}

static inline void vvel(Obj *o, V3 *out)
{
    VEnt *e = &o->vt[5];
    ((PFVR)e->f)(out, (char *)o + e->d);
}

void FUN_0025a3e8(Obj *o, char *group, char *mesh, char *tex, s64 mask, s32 flags)
{
    V3 pos __attribute__((aligned(16)));
    V3 vel __attribute__((aligned(16)));
    void *mem;
    Piece *pc;
    s32 yaw;
    Obj *model;
    Obj *tbl;
    s32 fl = 0x12E;

    if (flags & 0x200)
        fl = 0x812E;
    if (flags & 0x400)
        fl |= 0x40000;
    if (flags & 0x2000)
        fl |= 0x20000;
    mem = FUN_0017b380(0x248);
    pos = *vpos(o, 1);
    yaw = vint(o, 3);
    model = vget(vget(o, 39), 2);
    tbl = vget(vget(vget(o, 36), 8), 11);
    pc = PhProp_construct_0029dfd8(mem, &pos, yaw, model, tbl, group, mesh, tex, mask, fl, vflt(o, 15), 0);
    if (pc != 0) {
        V3 *pv;

        if (boot(vget(o, 42))) {
            pc->f188 = 1.0f;
        } else {
            pc->f188 = vflt(vget(o, 42), 13);
        }
        rnd_ball(&vel);
        cp(&pos, &vel);
        v3_scale(&pos, 40.0f);
        {
            Obj *q = vget((Obj *)pc, 39);
            VEnt *e = &q->vt[11];
            char *self = (char *)q + e->d;

            ((PFS)e->f)(self, vint(vget(o, 39), 10));
        }
        {
            Obj *q = vget(o, 35);

            pv = &vel;
            vvel(q, pv);
        }
        pc->fF4 = vel.x + pos.x;
        vvel(vget(o, 35), pv);
        pc->fF8 = vel.y + pos.y;
        FUN_0029e7b0(pc, 0x241);
        if (flags & 0x4000)
            FUN_0029d0b8(pc, 0);
        else if (flags & 0x8000)
            FUN_0029d0b8(pc, 0x12C);
        if (flags & 0x800)
            FUN_0029d108(pc, 0x3C);
    }
}
