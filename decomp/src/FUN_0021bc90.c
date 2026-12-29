/* FUN_0021bc90 (SpellMindControl): construtor. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8C60, 4");
asm(".extern D_003F8C64, 4");

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[4];
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0xC];
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Fx { s32 on; s32 id; } Fx;
typedef struct SpellMindControl {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 tEnd;               /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Fx fx;                  /* 0x3C */
    char mtx[0x30];         /* 0x44 */
} SpellMindControl;
typedef SpellMindControl Self;

extern VE D_003B9D48[];
extern char *D_003F8C60, *D_003F8C64;
extern s32 D_003F736C;
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Fx *, V3 *, V3 *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void fx_init(Fx *f) { f->on = 0; f->id = 0; }

Self *SpellMindControl_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    V3 a, b;
    Fx *f = &self->fx;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003B9D48;
    self->tEnd = 0;
    self->ev = 0;
    self->anim = 0;
    fx_init(f);
    lib_memset(self->mtx, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(f, &a, &b);
    self->tEnd = D_003F736C + FUN_001f4ba0(o, D_003F8C64, D_003F8C60, 1, 0x802, &self->anim, 0.02f);
    self->ev = FUN_00108660(self->anim, 3, 0.45f);
    return self;
}
