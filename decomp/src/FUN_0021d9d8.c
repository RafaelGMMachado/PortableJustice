/* FUN_0021d9d8: construtor de SpellPsychicPulse (base FUN_0019f2c8): inicia a animacao, marca o quadro final, toca o
 * som e agenda o evento do disparo. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C7C, 4");
asm(".extern D_003F8C78, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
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
typedef struct SpellPsychicPulse {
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
    void *anim;             /* 0x30 */
    s32 ev;                 /* 0x34: evento do disparo */
    s32 fired;              /* 0x38 */
} SpellPsychicPulse;
typedef SpellPsychicPulse Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003B9F10[], D_003DD0C8[];
extern char *D_003F8C7C, *D_003F8C78;

extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern void Spell_construct(Self *, s32, Owner *, Def *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

SpellPsychicPulse *SpellPsychicPulse_construct(SpellPsychicPulse *self, s32 a1, s32 a2, s32 lv, Owner *owner, Def *def)
{
    V3 v;
    void *anim;
    void *snd;

    Spell_construct(self, lv, owner, def, 1);
    self->vt = (VE *)D_003B9F10;
    anim = lump_get_entry(self->o->names[0], self->o->f3DC ? D_003F8C7C : D_003F8C78, 1);
    FUN_00106a88(0.2f, &self->o->pool, anim, 0x806);
    self->endAt = D_003F736C + FUN_001085f8(anim);
    snd = lump_get_entry(self->o->names[0], D_003DD0C8, 1);
    v = *o_pos(self->o);
    FUN_001a4640(snd, &v, 1.0f);
    self->anim = anim;
    self->ev = FUN_00108660(anim, 3, 0.28333333f);
    self->fired = 0;
    return self;
}
