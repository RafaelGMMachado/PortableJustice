/* FUN_002215c0: construtor de SpellHeal (base FUN_0019f2c8): inicia a animacao, marca o quadro final e o evento da cura e
 * toca os dois sons. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8CA8, 4");
asm(".extern D_003F8CAC, 4");
asm(".extern D_003F8CB0, 4");
asm(".extern D_003F8CB4, 4");
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Pool {
    char p00[6];
    u16 flags;              /* 0x06 */
} Pool;
typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    Pool pool;              /* 0x0A8 */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    s32 f3E0;               /* 0x3E0 */
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0x10];
    s32 f3F8;               /* 0x3F8 */
} Owner;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Node { struct Node *next; s32 f4, f8; Owner *obj; } Node;
typedef struct List { Node *head; } List;
typedef struct SpellHeal {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C: quadro inicial */
    s32 endAt;              /* 0x20: quadro final */
    char p24[8];
    VE *vt;                 /* 0x2C */
    List list;              /* 0x30 */
    s32 state;              /* 0x34 */
    s32 end;                /* 0x38 */
    s32 ev;                 /* 0x3C */
    s32 side;               /* 0x40 */
    void *anim;             /* 0x44 */
} SpellHeal;
typedef SpellHeal Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003BA248[];
typedef struct StrRef { char *p; } StrRef;
extern StrRef D_003F8CA8, D_003F8CAC, D_003F8CB0, D_003F8CB4;

extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern s32 D_003F6DEC;
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern void Spell_construct(Self *, s32, Owner *, Def *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

SpellHeal *SpellHeal_construct(SpellHeal *self, s32 a1, s32 a2, s32 lv, Owner *owner, Def *def)
{
    void *snd1;
    void *snd2;

    Spell_construct(self, lv, owner, def, 1);
    self->vt = (VE *)D_003BA248;
    self->list.head = 0;
    self->state = 0;
    self->end = 0;
    self->ev = D_003F6DEC;
    self->side = 0;
    self->anim = 0;
    self->end = D_003F736C + FUN_001f4ba0(owner, D_003F8CAC.p, D_003F8CA8.p, 1, 0x802, &self->anim, 0.05f);
    if (self->anim)
        self->ev = FUN_00108660(self->anim, 3, 0.33333f);
    snd1 = lump_get_entry(self->o->names[0], D_003F8CB0.p, 1);
    snd2 = lump_get_entry(self->o->names[0], D_003F8CB4.p, 1);
    FUN_001a43f8(snd1, self->o, 1.0f);
    FUN_001a43f8(snd2, self->o, 1.0f);
    return self;
}
