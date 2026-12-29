/* FUN_001e9310: poe no ator o escudo do SpellDome; se ja existe, renova o tempo e soma a duracao.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct Item {
    s32 f0;
    s32 f4;
    VE *vt;                 /* 0x008 */
    f32 fC;                 /* 0x00C */
    char p10[0x17C];
    f32 radius;             /* 0x18C */
    f32 power;              /* 0x190 */
    s32 frames;             /* 0x194 */
    char p198[8];
    Handle obj;             /* 0x1A0 */
} Item;

extern void *Power_EffectGLDome_type(void);
extern Item *Power_EffectGLDome_construct(void *, Actor *, f32, f32, f32);

extern void *FUN_0017b380(s32);
extern void *handle_target(Handle *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *o_148(void *o) { VE *e = VENT(o, 0x148); return ((PFP)e->f)((char *)o + e->d); }

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 list_add(void *l, Item *p)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Item *))e->f)((char *)l + e->d, p);
}

static inline void item_delete(Item *p)
{
    VE *e = &p->vt[21];

    ((void (*)(void *, s32))e->f)((char *)p + e->d, 3);
}

static inline void o_40(void *o, f32 v) { VE *e = VENT(o, 0x40); ((PFVF)e->f)((char *)o + e->d, v); }
static inline void o_50(void *o, f32 v) { VE *e = VENT(o, 0x50); ((PFVF)e->f)((char *)o + e->d, v); }

s32 FUN_001e9310(Actor *self, f32 radius, f32 power, f32 time)
{
    char *l = o_150(self);
    Item *x;

    {
        VE *e = VENT(l, 0x20);
        char *t = l + e->d;

        x = ((Item *(*)(void *, void *))e->f)(t, Power_EffectGLDome_type());
    }
    if (x && !x->obj.p) {
        item_delete(x);
        x = 0;
    }
    if (!x) {
        Item *p = Power_EffectGLDome_construct(FUN_0017b380(0x1A4), self, radius, power, time);

        if (list_add(o_150(self), p))
            return 1;
        if (p)
            item_delete(p);
        return 0;
    }
    x->fC = 1.0f;
    x->radius = radius;
    x->frames += (s32)(time * 60.0f);
    x->power = power;
    o_40(o_148(handle_target(&x->obj)), power);
    o_50(o_148(handle_target(&x->obj)), power);
    return 0;
}
