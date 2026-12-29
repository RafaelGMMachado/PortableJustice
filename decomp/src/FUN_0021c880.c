/* FUN_0021c880: destrutor de SpellPhaseCharge; limpa os campos do dono, devolve a velocidade 1.0 a animacao dele e
 * destroi o rastro e o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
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
typedef struct Handle { void *p; } Handle;
typedef struct Trail { char p00[8]; s32 f8; s32 fC; char p10[0x24]; } Trail;
typedef struct SpellPhaseCharge {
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
    Handle target;          /* 0x30 */
    Trail trail;            /* 0x34 */
    void *anim;             /* 0x68 */
    s32 ev1;                /* 0x6C: evento do golpe */
    s32 ev2;                /* 0x70: evento do fim */
} SpellPhaseCharge;
typedef SpellPhaseCharge Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003B9DE0[];

extern CheatLevel D_003F7F60;
extern void list_free_all(void *);
extern void FUN_0017b3b0(void *);
extern void Spell_destroy(Self *, s32);
extern void Power_GlowOscillator_destroy(Trail *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void set_speed(void *o, f32 v) { VE *e = VENT(o, 0x70); ((void (*)(void *, f32))e->f)((char *)o + e->d, v); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

void SpellPhaseCharge_destroy(SpellPhaseCharge *self, s32 flags)
{
    self->vt = (VE *)D_003B9DE0;
    self->o->f3E0 = 0;
    self->o->f3E4 = 0;
    self->o->f3F8 = 0;
    set_speed(o_150(self->o), 1.0f);
    Power_GlowOscillator_destroy(&self->trail, 2);
    list_free_all(&self->target);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
