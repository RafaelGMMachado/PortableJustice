/* FUN_00244190: construtor de SpellRapidFire (base FUN_0019f2c8): inicia a animacao, le o numero de tiros
   da tabela de atributos e toca o som. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9088, 4");
asm(".extern D_003F9098, 4");

typedef struct Nome { char *s; } Nome;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x25A];
    void **names;           /* 0x260 */
    char p264[0x494];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;

typedef struct Spell {      /* SpellRapidFire */
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 character;          /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    void *anim;             /* 0x38 */
    s32 shots;              /* 0x3C */
    f32 aimZ;               /* 0x40 */
} Spell;

typedef struct Forced { s32 n; } Forced;

extern char D_003BB760[], D_003D8E40[];
extern char *D_003A9DE8[];
extern Forced D_003F7F60;
extern s32 D_003F736C;
extern Nome D_003F9088;
extern Nome D_003F9098;

extern void Spell_construct(Spell *, s32, Actor *, s32, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Spell *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

Spell *SpellRapidFire_construct(Spell *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->state = 0;
    self->tEnd = 0;
    self->vt = D_003BB760;
    self->anim = 0;
    self->shots = 1;
    self->tEnd = D_003F736C + FUN_001f4ba0(o, 0, D_003F9088.s, 1, 0x806, &self->anim, 0.1f);
    self->shots = (s32)power_value(&self->def->info, D_003D8E40, D_003A9DE8[(u8)get_character(self)]);
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9098.s, 1), self->o, 1.0f);
    return self;
}
