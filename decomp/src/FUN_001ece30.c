/* FUN_001ece30: fabrica do efeito FUN_001ecf40 (0x1C8 bytes): se a lista do ator ainda nao tem o item, cria e adiciona.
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

typedef struct Item { s32 f0; s32 f4; VE *vt; } Item;

extern void *Power_EffectGLHammer_type(void);
extern Item *Power_EffectGLHammer_construct(void *, Actor *, s32, Info *, f32);

extern void *FUN_0017b380(s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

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

s32 FUN_001ece30(Actor *self, s32 lvl, Info *info, f32 range)
{
    char *l = o_150(self);
    s32 r;

    {
        VE *e = VENT(l, 0x20);
        char *t = l + e->d;

        r = ((s32 (*)(void *, void *))e->f)(t, Power_EffectGLHammer_type());
    }
    if (!r) {
        Item *p = Power_EffectGLHammer_construct(FUN_0017b380(0x1C8), self, lvl, info, range);

        if (list_add(o_150(self), p))
            return 1;
        if (p)
            item_delete(p);
    }
    return 0;
}
