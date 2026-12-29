/* FUN_002f90b0: cria um efeito para cada bit ligado da mascara de cada um dos dois grupos (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
};

typedef struct Obj {
    struct VEnt *vt;
} Obj;

typedef struct Self {
    struct VEnt *vt;            /* 0x000 */
    char p4[0x58 - 4];
    f32 height;                 /* 0x058 */
    char p5C[0x70 - 0x5C];
    s32 f70;                    /* 0x070 */
    s32 state;                  /* 0x074 */
    s32 f78;                    /* 0x078 */
} Self;

typedef struct Fx {
    char p0[0xF4];
    f32 x;                      /* 0x0F4 */
    f32 y;                      /* 0x0F8 */
} Fx;

typedef struct Pair { s32 v[2]; } Pair;

typedef V3 *(*PtrFn)(void *self);
typedef V3 (*ValFn)(void *self);
typedef f32 (*FloatFn)(void *self);
typedef Obj *(*ObjFn)(void *self);
typedef s32 (*IntFn)(void *self);
typedef s64 (*MaskFn)(void *self);
typedef void (*SetFn)(void *self, s32 v);

extern s32 D_003F7368;
extern Pair D_003F9C50[];
extern s32 D_003FBD3C[1];
extern char D_003E8D20[];
extern char D_003E8E48[];
extern char D_003E8E58[];

extern f32 FUN_001b5610(s32 world, V3 *p, f32 r);
extern void *FUN_0017b380(u32 size);
extern Fx *PhProp_construct_0029dfd8(void *mem, V3 *pos, s32 a, s32 b, s32 c, char *d, char *e, char *g, s64 mask, s32 flags, f32 f, s32 h);
extern V3 FUN_00188d68(Self *self);
extern void FUN_0029e7b0(Fx *fx, s32 id);

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline V3 * vptr(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((PtrFn)e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((FloatFn)e->fn)((char *)o + e->delta);
}

static inline Obj * vobj(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((ObjFn)e->fn)((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((IntFn)e->fn)((char *)o + e->delta);
}

static inline s64 vmask(Obj *o, s32 n)
{
    struct VEnt *e = &o->vt[n];

    return ((MaskFn)e->fn)((char *)o + e->delta);
}

static inline void vset(Obj *o, s32 n, s32 v)
{
    struct VEnt *e = &o->vt[n];

    ((SetFn)e->fn)((char *)o + e->delta, v);
}

static inline Obj *mgr(Self *self)
{
    return vobj((Obj *)self, 39);
}

static inline s32 bit_on(s64 m)
{
    return ((s32)m & 1) == 0;
}

typedef void (*OutFn)(V3 *out, void *self);

static inline void get_pos(V3 *out, Obj *t)
{
    struct VEnt *e = &t->vt[5];

    ((OutFn)e->fn)(out, (char *)t + e->delta);
}

static inline void set_team(Obj *o, s32 *p)
{
    struct VEnt *e = &o->vt[9];

    ((SetFn)e->fn)((char *)o + e->delta, *p);
}

void FUN_002f90b0(Self *self)
{
    Obj *m;
    union {
        V3 pos;
        Pair ids;
    } u;
    s32 saved;
    s32 i;
    s32 fl = 0x812E;

    self->state = 5;
    self->f78 = 0;
    u.pos = *vptr((Obj *)self, 1);
    self->height = FUN_001b5610(D_003F7368, &u.pos, vfloat((Obj *)self, 5));
    self->f70 = 0;
    D_003FBD3C[0] = D_003FBD3C[0] - 1;
    if (self->height < -120.0f)
        self->height = -120.0f;
    {
        s32 *p = u.ids.v;

        i = 1;
        saved = vint(mgr(self), 8);
        u.ids = D_003F9C50[0];
        for (; i >= 0; i--, p++) {
            s64 mask;
            s32 bit;

            set_team(mgr(self), p);
            for (mask = vmask(mgr(self), 6), bit = 0; mask; mask >>= 1, bit++) {
                if (!bit_on(mask)) {
                    void *mem = FUN_0017b380(0x248);
                    V3 pos = *vptr((Obj *)self, 1);
                    s32 a = vint((Obj *)self, 3);
                    s32 b = vint(mgr(self), 2);
                    s32 c = vint(vobj(vobj((Obj *)self, 36), 8), 11);
 Fx *fx = PhProp_construct_0029dfd8(mem, &pos, a, b, c, D_003E8D20, D_003E8E48, D_003E8E58, (s64)1 << bit, fl, vfloat((Obj *)self, 15), 0);
                    if (fx) {
                        V3 w;
                        V3 *pw;

                        pos = FUN_00188d68(self);
                        v3_scale(&pos, 80.0f);
                        { Obj *tt = vobj((Obj *)self, 35); pw = &w; get_pos(pw, tt); }
                        fx->x = w.x + pos.x;
                        get_pos(pw, vobj((Obj *)self, 35));
                        fx->y = w.y + pos.y;
                        FUN_0029e7b0(fx, 0x241);
                    }
                }
            }
        }
    }
    vset(mgr(self), 9, saved);
}
