/* FUN_00208e80: construtor de SpellFlashBang (base FUN_0019f2c8): carrega o modelo da granada e a animação de arremesso
 * e agenda os dois eventos dela. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B50, 4");
asm(".extern D_003F8B54, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellFlashBang {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    f32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    void *model;            /* 0x30: granada */
    void *anim;             /* 0x34 */
    s32 ev38;               /* 0x38: evento do arremesso */
    s32 ev3C;               /* 0x3C: evento do som */
    s32 t0;                 /* 0x40: quadro do arremesso */
} SpellFlashBang;

extern char *D_003F8B50, *D_003F8B54;
extern char D_003B9550[], D_003DBC08[];

extern void *Spell_construct(SpellFlashBang *, s32, Owner *, s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_00106938(Pool *, void *, s32, f32, f32);
extern s32 FUN_00108660(void *, s32, f32);

SpellFlashBang *SpellFlashBang_construct(SpellFlashBang *self, s32 a1, s32 a2, s32 level, Owner *owner, s32 def)
{
    void *anim;

    Spell_construct(self, level, owner, def, 1);
    self->model = 0;
    self->vt = D_003B9550;
    self->model = lump_get_entry(self->o->names[0], D_003DBC08, 1);
    self->state = 3;
    anim = lump_get_entry(self->o->names[0], self->o->f3DC ? D_003F8B54 : D_003F8B50, 1);
    FUN_00106938(&self->o->pool, anim, 0x802, 0.1f, 0.2f);
    self->anim = anim;
    self->ev3C = FUN_00108660(anim, 3, 0.2f);
    self->ev38 = FUN_00108660(self->anim, 3, self->o->f3DC ? 0.2f : 0.51666665f);
    self->t0 = 0;
    return self;
}
