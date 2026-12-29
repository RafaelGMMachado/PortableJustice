/* FUN_0011ec78: construtor do componente que troca as flags do dono e instala um callback.
 * Irmao do destrutor FUN_0011ee58. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Cb {
    char p0[8];
    const char *vt;     /* 0x8 */
    void *fn;           /* 0xC */
    s16 f10;
    s16 f12;
} Cb;

typedef struct Self {
    s32 f0;
    s32 h4;             /* 0x4: handle */
    const char *vt;     /* 0x8 */
    s32 fC;             /* 0xC */
    s64 flags;
    Cb cb;              /* 0x18 */
    s32 f2C;            /* 0x2C */
} Self;

typedef struct Res {
    char p0[0xC];
    void *fC;
} Res;

typedef void *(*GetFn)(void *);
typedef void (*AddFn)(void *, Cb *);

extern char D_003B5218[], D_003B57D8[];
extern void Effect_construct(Self *, Obj *);
extern void ScriptFunction_construct_0019d000(Cb *);
extern void ScriptFunction_destroy(Cb *, s32);
extern void FUN_0019d0c0(Cb *, Res *);
extern Obj *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void func_0011E9F0(void);

static inline void *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((GetFn)e->f)((char *)o + e->d);
}

static inline void cb_init(Cb *c, void *fn) {
    ScriptFunction_construct_0019d000(c);
    c->fn = fn;
    c->f12 = 0;
    c->vt = D_003B57D8;
}

static inline void cb_done(Cb *c) {
    c->vt = D_003B57D8;
    ScriptFunction_destroy(c, 2);
}

Self *EffectCharmed_construct(Self *self, Obj *owner, s64 flags, s32 a3, s32 *color) {
    s64 mask;
    s64 f;
    Res *r;
    Obj *o;
    VEnt *e;
    char *th;
    s32 c;

    Cb *sub = &self->cb;
    s32 *h;

    Effect_construct(self, owner);
    self->fC = a3;
    self->flags = 0;
    self->vt = D_003B5218;
    cb_init(sub, 0);
    c = 0x80;
    if (color)
        c = *color;
    self->f2C = c;
    h = &self->h4;
    mask = (s64)0xF000 << 21;
    {
        Obj *a = handle_target(h);
        flags &= mask;
        f = actor_get_flags(a);
    }
    self->flags = f & mask;
    f &= (((s64)(s32)0x87FFFFFF << 6) | 0x3F);
    f |= flags;
    FUN_00188fd0(handle_target(h), f);
    r = vget(vget(vget(owner, 36), 11), 5);
    FUN_0019d0c0(sub, r);
    sub->fn = r->fC;
    sub->f12 = 0;
    o = vget(vget(owner, 36), 11);
    e = &o->vt[4];
    th = (char *)o + e->d;
    {
        Cb tmp;
        cb_init(&tmp, (void *)func_0011E9F0);
        ((AddFn)e->f)(th, &tmp);
        cb_done(&tmp);
    }
    return self;
}
