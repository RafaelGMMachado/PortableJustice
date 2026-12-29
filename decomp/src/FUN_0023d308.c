/* FUN_0023d308: construtor da SpellWhirlpool (base FUN_0019f2c8, vtable D_003BB2A0): zera o jato, começa a animação
   e toca o som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8FC0, 4");
asm(".extern D_003F8FC4, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor {
    char p000[0x260];
    void **bank;            /* 0x260 */
} Actor;

typedef struct Bolt {
    s32 f0;
    s32 f4;
    char seg[0x30];         /* 0x08 */
} Bolt;

/* SpellWhirlpool (nome do RTTI) */
typedef struct Whirlpool {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    void *def;              /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    Bolt bolt;              /* 0x3C */
    s32 count;              /* 0x74 */
    void *anim;             /* 0x78 */
} Whirlpool;

extern char D_003BB2A0[];
extern s32 D_003F736C;
extern struct { char *s; } D_003F8FC0;
extern char *D_003F8FC4;

extern void Spell_construct(Whirlpool *, s32, Actor *, s32, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Bolt *, V3 *, V3 *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void bolt_init(Bolt *b)
{
    V3 p;
    V3 d;

    b->f0 = 0;
    b->f4 = 0;
    lib_memset(b->seg, 0, 0x30);
    v3_set(&p, 0.0f, 0.0f, 0.0f);
    v3_set(&d, 0.0f, 1.0f, 0.0f);
    FUN_00383760(b, &p, &d);
}

Whirlpool *SpellWhirlpool_construct(Whirlpool *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB2A0;
    self->state = 0;
    self->end = 0;
    self->ev = 0;
    bolt_init(&self->bolt);
    self->count = 10;
    self->anim = 0;
    self->end = D_003F736C + FUN_001f4ba0(o, D_003F8FC0.s, D_003F8FC0.s, 1, 0x802, &self->anim, 0.02f);
    self->ev = FUN_00108660(self->anim, 3, 0.55f);
    FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F8FC4, 1), self->o, 1.0f);
    return self;
}
