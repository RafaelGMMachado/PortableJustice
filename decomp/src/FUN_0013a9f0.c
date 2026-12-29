/* FUN_0013a9f0 (EffectLassoCapture): construtor: guarda o primeiro alvo, se ele puder ser laçado, procura os
   vizinhos e toca o som. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F7240, 4");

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

extern void Effect_construct(Self *, Actor *);
extern void handle_set(Handle *, void *);
static inline void h_ctor(Handle *h) { h->p = 0; handle_set(h, 0); }
extern void *handle_target(void *);
extern void list_free_all(void *);
extern char *FUN_001c0498(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern char D_003B23D8[];
extern char *D_003F7240;
extern void FUN_003837c8(void *, f32);
extern s32 EffectNoLasso_type(void);
extern void lasso_capture_nearby(Self *);
typedef struct Part { char p00[0xC]; s32 f0C; } Part;

/* consulta por typeid ao componente do ator (slot 0x150) */
static inline Part *part_of(void *t)
{
    VE *e = VENT(t, 0x20);
    char *self = (char *)t + e->d;

    return ((Part *(*)(void *, s32))e->f)(self, EffectNoLasso_type());
}

static inline f32 fmax_s(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;

    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}

Self *EffectLassoCapture_construct(Self *self, Actor *hero, s32 kind, Handle *h, s32 max, f32 scale, f32 radius)
{
    Handle *t;
    s32 n;
    Part *part;

    Effect_construct(self, hero);
    self->kind = kind;
    self->vt = D_003B23D8;
    FUN_003837c8(&self->time, 0.0f);
    self->hero = hero;
    self->sound = -1;
    self->rope = 0;
    t = self->target;
    n = 10;
    do {
        h_ctor(t);
        t++;
        n--;
    } while (n != -1);
    self->max = max;
    self->radius = fmax_s(radius, 4.0f);
    part = part_of(vptr(handle_target(h), 0x150));
    if (!part || !part->f0C) {
        self->count = 1;
        handle_set(self->target, handle_target(h));
    } else {
        self->count = 0;
    }
    self->scale = scale;
    lasso_capture_nearby(self);
    self->sound = FUN_001a43f8(lump_get_entry(FUN_001c0498(3), D_003F7240, 1), handle_target(&self->owner), 1.0f);
    FUN_001a36b8(self->sound);
    list_free_all(h);
    return self;
}
