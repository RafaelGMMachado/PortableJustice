/* Último estado do SpellTakeDown: solta o alvo e, no fim da animação, encerra o poder. Nomes são hipóteses. */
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

extern s32 D_003F736C;

extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(Actor *);

static inline Actor *vget(Actor *o, s32 n)
{
    VE *e = &o->vt[n];

    return ((Actor *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 h_ok(Handle *h) { return h->p != 0; }

/* Avisa o componente de reações do alvo. */
static inline void react(Handle *h, s32 what)
{
    Actor *c = vget(vget(handle_target(h), 0x24), 7);
    VE *e = &c->vt[5];
    char *t = (char *)c + e->d;

    ((void (*)(void *, Actor *, s32))e->f)(t, handle_target(h), what);
}

void FUN_0020e428(TakeDown *self)
{
    if (h_ok(&self->target) && self->held) {
        if (!(actor_get_flags(handle_target(&self->target)) & 0x800000))
            react(&self->target, 0x15);
        self->held = 0;
    }
    if (D_003F736C >= self->tEnd)
        ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
}
