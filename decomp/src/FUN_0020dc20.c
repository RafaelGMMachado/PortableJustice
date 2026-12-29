/* Destrutor do SpellTakeDown: solta o alvo que ainda estiver preso e libera o handle. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 p4, p8;
    Actor *o;               /* 0x0C */
} Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct TakeDown {
    char p00[8];
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 event;              /* 0x38 */
    Handle target;          /* 0x3C */
    s32 held;               /* 0x40 */
    void *anim;             /* 0x44 */
} TakeDown;

extern VE D_003B9718[];

extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(Actor *);
extern void list_free_all(Handle *);
extern void Spell_destroy(TakeDown *, s32);
extern void FUN_0017b3b0(TakeDown *);

static inline Actor *vget(Actor *o, s32 n)
{
    VE *e = &o->vt[n];

    return ((Actor *(*)(void *))e->f)((char *)o + e->d);
}

/* Avisa o componente de reações do alvo. */
static inline void react(Handle *h, s32 what)
{
    Actor *c = vget(vget(handle_target(h), 0x24), 7);
    VE *e = &c->vt[5];
    char *t = (char *)c + e->d;

    ((void (*)(void *, Actor *, s32))e->f)(t, handle_target(h), what);
}

void SpellTakeDown_destroy(TakeDown *self, s32 flags)
{
    self->vt = D_003B9718;
    if (self->held && self->target.p) {
        if (!(actor_get_flags(handle_target(&self->target)) & 0x800000))
            react(&self->target, 0x15);
        self->held = 0;
    }
    list_free_all(&self->target);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
