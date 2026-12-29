/* FUN_0013abb8 (EffectLassoCapture): destrutor: devolve a corda ao heroi, avisa cada alvo e solta os handles.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

/* no da corda e corda */
typedef struct Node { V3 pos; V3 vel; } Node;

typedef struct Rope {
    s32 count;
    char p04[0x10];
    Node *node;             /* 0x14 */
} Rope;

typedef struct Timer { s32 last; f32 t; } Timer;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x49C];
    Rope *rope;             /* 0x4A0 */
    char p4A4[0x2E0];
    s32 action;             /* 0x784 */
} Actor;

/* EffectLassoCapture (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 f0C;                /* 0x0C */
    s32 kind;               /* 0x10 */
    Timer time;             /* 0x14 */
    f32 radius;             /* 0x1C */
    Rope *rope;             /* 0x20 */
    Actor *hero;            /* 0x24 */
    s32 count;              /* 0x28 */
    s32 sound;              /* 0x2C */
    Handle target[11];      /* 0x30 */
    f32 scale;              /* 0x5C */
    s32 max;                /* 0x60 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

extern void *handle_target(void *);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);
extern char D_003B23D8[];
extern void FUN_00196f30(void *, s32);
extern void FUN_00197608(void *, s32, void *, f32);
extern void FUN_001a4038(s32);

typedef struct V2 { f32 x, y; } V2;

static inline void release(void *t, Handle *h)
{
    VE *e = VENT(t, 0x38);
    char *self = (char *)t + e->d;

    ((void (*)(void *, void *, s32))e->f)(self, handle_target(h), 0x20);
}

void EffectLassoCapture_destroy(Self *self, s32 flags)
{
    s32 i;
    Handle *h;

    self->vt = D_003B23D8;
    if (self->rope) {
        V2 v;

        FUN_00196f30(self->rope, self->f0C);
        v.x = 1.0f;
        v.y = 0.0f;
        FUN_00197608(self->rope, 4, &v, 5.0f);
        self->hero->rope = self->rope;
    }
    FUN_001a4038(self->sound);
    for (i = 0; i < self->count; i++)
        release(vptr(vptr(handle_target(&self->target[i]), 0x120), 0x38), &self->target[i]);
    h = self->target;
    if (h) {
        Handle *p = h + 11;

        while (h != p) {
            p--;
            list_free_all(p);
        }
    }
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
