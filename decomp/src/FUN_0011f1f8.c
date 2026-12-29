/* FUN_0011f1f8: construtor de efeito preso ao ator, irmao de FUN_0011ff30 (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct VObj {
    VEntry *vt;
} VObj;

typedef struct Slot {
    void *res;
    s32 f4;
    f32 f8;
    char padC[4];
    f32 f10;
    char pad14[8];
    s16 f1C;
    s16 f1E;
} Slot;

typedef struct Anim {
    s32 f0;
    u8 f4;
    u8 f5;
    char pad6[2];
    Slot slot[1];
} Anim;

typedef struct Obj {
    s32 f0;
    s32 f4;
    const void *vt;
    s32 fC;
    s32 f10;
    V3 pos;
    char sub[0x30];
    Anim anim;
} Obj;

typedef VObj *(*GetFn)(void *);
typedef s32 (*IdFn)(void *);
typedef void (*SetFn)(void *, u8);

extern char D_003B5160[];
extern char D_003CAB78[];
extern char D_003CAB88[];
extern char D_003CAB98[];
extern char D_003CABA8[];
extern V3 D_004D5838;

extern void Effect_construct(Obj *, VObj *);
typedef void (*AddFn)(void *, VObj *, s32);
extern void StandardModel_construct_002bf378(void *);
extern void *lump_get_entry(char *, char *, s32);
extern void StandardModel_v3(void *, void *);
extern void StandardModel_v5(void *, void *);
extern void FUN_00106570(Anim *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define GET(o, off) (((GetFn)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d))

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void Anim_init(Anim *a)
{
    Slot *p;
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

static inline s32 Obj_id(VObj *o)
{
    return ((IdFn)VENT(o, 0x20)->f)((char *)o + VENT(o, 0x20)->d);
}

Obj *EffectStunned_construct(Obj *self, VObj *actor, s32 kind)
{
    VObj *l;
    VObj *m;

    Effect_construct(self, actor);
    self->fC = kind;
    self->f10 = 0;
    self->vt = D_003B5160;
    v3_zero(&self->pos);
    StandardModel_construct_002bf378(self->sub);
    Anim_init(&self->anim);
    l = GET(actor, 0x120);
    m = GET(l, 0x38);
    ((AddFn)VENT(m, 0x30)->f)((char *)m + VENT(m, 0x30)->d, actor, 8);
    if (!Obj_id(GET(actor, 0x130))) {
        VObj *n;

        self->f10 = 1;
        n = GET(actor, 0x130);
        {
            VEntry *e = VENT(n, 0x18);
            char *o = (char *)n + e->d;

            ((SetFn)e->f)(o, Obj_id(GET(actor, 0x130)) | 1);
        }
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
