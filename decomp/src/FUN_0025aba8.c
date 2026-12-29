/* FUN_0025aba8: comando de script: solta uma peça com física para cada bit pedido que ainda não estava ligado. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char *p; } __attribute__((aligned(16))) Handle;
/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad04[0x28];
    char *name;     /* 0x2C */
} Obj;

typedef Obj *(*PFO)(void *);
typedef struct { char s[0x110]; } __attribute__((aligned(16))) Name;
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
typedef s64 (*PFL)(void *);
typedef void (*PFS)(void *, s32);
asm(".extern D_003F9208, 8");
extern char D_003F9208[8];
asm(".extern D_003F9218, 8");
extern char D_003F9218[8];
asm(".extern D_003F9220, 8");
extern char D_003F9220[8];
extern u32 D_003F7278;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern void *FUN_0017b380(s32 size);
extern Piece *PhProp_construct_0029dfd8(void *mem, V3 *pos, s32 yaw, Obj *model, Obj *tbl, char *group, char *mesh, char *tex, s64 mask, s32 flags, f32 scale, s32 last);
extern void FUN_0029e7b0(Piece *, s32);
extern void *EffectFrozen_type(void);
extern void FUN_0019d250(Name *n, char *suffix);
extern char *lib_strchr(char *s, s32 c);

static inline void name_make(Name *n, void *ctx, s32 id, char *suffix)
{
    char *dot;

    FUN_0019d198(n, ctx, id);
    dot = lib_strchr(n->s, 0x2E);
    if (dot != 0) {
        *dot = 0;
    }
    FUN_0019d250(n, suffix);
}

static inline s32 clear(s64 m) { return !(m & 1); }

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

static inline s64 vmask(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFL)e->f)((char *)o + e->d);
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

static inline void vset(Obj *o, s32 n, s32 v)
{
    VEnt *e = &o->vt[n];
    ((PFS)e->f)((char *)o + e->d, v);
}

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 srnd(void) { return irand() * (1.0f / 65536.0f) * 2.0f - 1.0f; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void rnd_ball(V3 *out, V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(r, srnd(), srnd(), srnd());
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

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

s32 FUN_0025aba8(void *ctx, s32 *args)
{
    Handle h;
    Handle *hp = &h;
    s32 fl = 0x12E;
    Name group;
    Name mesh;
    Name tex;
    V3 pos __attribute__((aligned(16)));
    V3 vel __attribute__((aligned(16)));

    h.p = 0;
    FUN_00393d30(hp, args[1]);
    name_make(&group, ctx, args[2], D_003F9208);
    name_make(&mesh, ctx, args[3], D_003F9220);
    name_make(&tex, ctx, args[4], D_003F9218);
    if (h.p != 0 && args[5] != 0 && !(vint(vget(FUN_00393d48(hp), 39), 8) & args[5])) {
        s32 old;
        s64 bits;
        s32 i;

        {
            Obj *o = FUN_00393d48(hp);

            do {
                i = 0;
            } while (0);
            old = vint(vget(o, 39), 8);
        }

        vset(vget(FUN_00393d48(hp), 39), 9, args[5]);
        bits = vmask(vget(FUN_00393d48(hp), 39), 6);
        while (bits != 0) {
            if (!clear(bits)) {
                void *mem = FUN_0017b380(0x248);
                Handle *ph = &h;
                Piece *pc;
                s32 yaw;
                Obj *model;
                Obj *tbl;

                pos = *vpos(FUN_00393d48(ph), 1);
                yaw = vint(FUN_00393d48(ph), 3);
                model = vget(vget(FUN_00393d48(ph), 39), 2);
                tbl = vget(vget(vget(FUN_00393d48(ph), 36), 8), 11);
                pc = PhProp_construct_0029dfd8(mem, &pos, yaw, model, tbl, FUN_0019d240(&group), FUN_0019d240(&mesh), FUN_0019d240(&tex), (s64)1 << i, fl, vflt(FUN_00393d48(ph), 15), 0);
                if (pc != 0) {
                    V3 *pv;
                    Handle *pk;

                    if (boot(vget(FUN_00393d48(ph), 42))) {
                        pc->f188 = 1.0f;
                    } else {
                        pc->f188 = vflt(vget(FUN_00393d48(ph), 42), 13);
                    }
                    rnd_ball(&pos, &vel);
                    pk = &h;
                    v3_scale(&pos, 80.0f);
                    {
                        Obj *o = vget((Obj *)pc, 39);
                        VEnt *e = &o->vt[11];
                        char *self = (char *)o + e->d;

                        ((PFS)e->f)(self, vint(vget(FUN_00393d48(pk), 39), 10));
                    }
                    {
                        Obj *o = vget(FUN_00393d48(pk), 35);

                        pv = &vel;
                        vvel(o, pv);
                    }
                    pc->fF4 = vel.x + pos.x;
                    vvel(vget(FUN_00393d48(pk), 35), pv);
                    pc->fF8 = vel.y + pos.y;
                    FUN_0029e7b0(pc, 0x241);
                }
            }
            bits >>= 1;
            i++;
        }
        vset(vget(FUN_00393d48(&h), 39), 9, old);
    }
    return 0;
}
