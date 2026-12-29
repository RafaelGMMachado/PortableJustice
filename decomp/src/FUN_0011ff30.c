/* Construtor derivado de FUN_0011b358: efeito com 1 slot de animacao (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3__FUN_0011ff30 {
    f32 x;
    f32 y;
    f32 z;
} V3__FUN_0011ff30;

typedef struct VEntry__FUN_0011ff30 {
    s16 d;
    s16 pad;
    void *f;
} VEntry__FUN_0011ff30;

typedef struct VObj__FUN_0011ff30 {
    VEntry__FUN_0011ff30 *vt;
} VObj__FUN_0011ff30;

typedef struct Slot__FUN_0011ff30 {
    void *res;
    s32 f4;
    f32 f8;
    char padC[4];
    f32 f10;
    char pad14[8];
    s16 f1C;
    s16 f1E;
} Slot__FUN_0011ff30;

typedef struct Anim__FUN_0011ff30 {
    s32 f0;
    u8 f4;
    u8 f5;
    char pad6[2];
    Slot__FUN_0011ff30 slot[1];
} Anim__FUN_0011ff30;

typedef struct Obj__FUN_0011ff30 {
    s32 f0;
    s32 f4;
    const void *vt;
    V3__FUN_0011ff30 pos;
    char sub[0x30];
    Anim__FUN_0011ff30 anim;
} Obj__FUN_0011ff30;

typedef VObj__FUN_0011ff30 *(*GetFn__FUN_0011ff30)(void *);
typedef s32 (*IdFn__FUN_0011ff30)(void *);
typedef void (*SetFn__FUN_0011ff30)(void *, u8);

extern char D_003B50A8[];
extern char D_003CAB78[];
extern char D_003CAB88[];
extern char D_003CAB98[];
extern char D_003CABA8[];
extern V3__FUN_0011ff30 D_004D5838;

extern void Effect_construct(Obj__FUN_0011ff30 *, VObj__FUN_0011ff30 *);
extern void StandardModel_construct_002bf378(void *);
extern void *lump_get_entry(char *, char *, s32);
extern void StandardModel_v3(void *, void *);
extern void StandardModel_v5(void *, void *);
extern void FUN_00106570(Anim__FUN_0011ff30 *);

#define VENT(o, off) ((VEntry__FUN_0011ff30 *)((char *)(o)->vt + (off)))
#define GET(o, off) (((GetFn__FUN_0011ff30)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d))

static inline void v3_zero(V3__FUN_0011ff30 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void Anim_init(Anim__FUN_0011ff30 *a)
{
    Slot__FUN_0011ff30 *p;
    s32 n;

    a->f0 = 0;
    p = a->slot;
    n = 0;
    do {
        p->res = 0;
        p->f4 = 0;
        p->f1C = 0;
        p++;
        n--;
    } while (n != -1);
    a->f5 = 1;
}

static inline s32 Obj_id(VObj__FUN_0011ff30 *o)
{
    return ((IdFn__FUN_0011ff30)VENT(o, 0x20)->f)((char *)o + VENT(o, 0x20)->d);
}

Obj__FUN_0011ff30 *EffectFunctionallyStunned_construct(Obj__FUN_0011ff30 *self, VObj__FUN_0011ff30 *actor)
{
    VObj__FUN_0011ff30 *l;

    Effect_construct(self, actor);
    self->vt = D_003B50A8;
    v3_zero(&self->pos);
    StandardModel_construct_002bf378(self->sub);
    Anim_init(&self->anim);
    l = GET(actor, 0x130);
    {
        VEntry__FUN_0011ff30 *e = VENT(l, 0x18);
        char *o = (char *)l + e->d;

        ((SetFn__FUN_0011ff30)e->f)(o, Obj_id(GET(actor, 0x130)) | 1);
    }
    self->pos = D_004D5838;
    StandardModel_v3(self->sub, lump_get_entry(D_003CAB78, D_003CAB88, 1));
    StandardModel_v5(self->sub, lump_get_entry(D_003CAB78, D_003CAB98, 1));
    FUN_00106570(&self->anim);
    self->anim.slot[0].f1C = 1;
    self->anim.slot[0].f8 = 1.0f;
    self->anim.slot[0].f10 = 1.0f;
    self->anim.slot[0].res = lump_get_entry(D_003CAB78, D_003CABA8, 1);
    self->anim.f4 = 1;
    return self;
}
