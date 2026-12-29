#include "../include/function_names.h"
#include "../include/common.h"

/* EffectBunny::~EffectBunny. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

typedef struct Emit { s32 f0; s32 f4; char *vt; s32 fC[2]; } Emit;
typedef struct Bunny {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 time;       /* 0x0C, quadros restantes */
    s32 total;      /* 0x10 */
    s32 done;       /* 0x14, ja' explodiu */
    s32 hidden;     /* 0x18 */
    Emit em;        /* 0x1C */
    s32 f30;        /* 0x30 */
    f32 scale;      /* 0x34 */
    f32 speed;      /* 0x38 */
    f32 factor;     /* 0x3C */
} Bunny;

typedef struct Item { s32 a; s32 b; char *vt; } Item;

extern char D_003B4FF0[];
extern char D_003B57D8[];
extern void *EffectImmunities_type(void);
extern void ScriptFunction_destroy(void *, s32);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

static inline Item *find_item(void *a)
{
    char *o = VC(char *, a, 0x150);
    VE *e = VENT(o, 0x20);
    char *t = o + e->d;

    return ((Item *(*)(void *, void *))e->f)(t, EffectImmunities_type());
}
static inline void emit_dtor(Emit *m)
{
    m->vt = D_003B57D8;
    ScriptFunction_destroy(m, 2);
}

void EffectBunny_destroy(Bunny *self, s32 flags)
{
    Item *it;

    self->vt = D_003B4FF0;
    VC1(void, handle_target(&self->h), 0x80, f32, self->scale);
    VC1(void, handle_target(&self->h), 0x30, f32, self->speed);
    it = find_item(handle_target(&self->h));
    DESTROY(it);
    emit_dtor(&self->em);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
