/* FUN_0023c638: construtor da SpellWaterbolt (base FUN_0019f2c8, vtable D_003BB208). Zera o jato, começa a
   animação, escolhe o alvo à frente do ator e toca o som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

asm(".extern D_003F8FB0, 4");
asm(".extern D_003F8FB4, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor {
    char p000[0x260];
    void **bank;            /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct Bolt {
    s32 f0;
    s32 f4;
    char seg[0x30];         /* 0x08 */
} Bolt;

typedef struct Water {
    char p00[8];
    s32 level;              /* 0x08 */
    void *def;              /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    void *target;           /* 0x3C */
    Bolt bolt;              /* 0x40 */
    void *anim;             /* 0x78 */
} Water;

extern char D_003BB208[];
extern s32 D_003F736C;
extern struct { s64 v; } D_003F7D88;
extern struct { char *s; } D_003F8FB0;
extern char *D_003F8FB4;

extern void Spell_construct(Water *, s32, Actor *, s32, s32);
extern void handle_set(void **, void *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Bolt *, V3 *, V3 *);
#ifdef __mips__
extern s32 FUN_001f4ba0(Actor *, f32, char *, char *, s32, s32, void **);
#else
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
#endif
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void *FUN_001f4d80(Actor *, f32, f32, s32, f32, s32, s64, s32);
#else
extern void *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

static inline void h_init(void **h, void *o) { *h = 0; handle_set(h, o); }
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

Water *SpellWaterbolt_construct(Water *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    s64 mask;
    void *t;

    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB208;
    self->state = 0;
    self->end = 0;
    self->ev = 0;
    h_init(&self->target, 0);
    bolt_init(&self->bolt);
    self->anim = 0;
#ifdef __mips__
    self->end = D_003F736C + FUN_001f4ba0(o, 0.02f, D_003F8FB0.s, D_003F8FB0.s, 1, 0x802, &self->anim);
#else
    self->end = D_003F736C + FUN_001f4ba0(o, D_003F8FB0.s, D_003F8FB0.s, 1, 0x802, &self->anim, 0.02f);
#endif
    self->ev = FUN_00108660(self->anim, 3, 0.4f);
    mask = D_003F7D88.v | (((s64)0x8000 << 22) | 0x20200);
    FUN_00181bb8(&mask);
#ifdef __mips__
    t = FUN_001f4d80(o, 0.0f, 2000.0f, o->f3DC, 50.0f, 1, (s64)0x8000 << 21, 0);
#else
    t = FUN_001f4d80(o, o->f3DC, 1, (s64)0x8000 << 21, 0, 0.0f, 2000.0f, 50.0f);
#endif
    if (!t)
#ifdef __mips__
        t = FUN_001f4d80(o, 0.0f, 2000.0f, o->f3DC, 50.0f, 1, (s64)0x8000 << 18, 0);
#else
        t = FUN_001f4d80(o, o->f3DC, 1, (s64)0x8000 << 18, 0, 0.0f, 2000.0f, 50.0f);
#endif
    handle_set(&self->target, t);
    FUN_00181bd0();
    FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F8FB4, 1), self->o, 1.0f);
    return self;
}
