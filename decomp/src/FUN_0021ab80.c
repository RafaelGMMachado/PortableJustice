/* FUN_0021ab80: construtor de SpellMindBomb (base FUN_0019f2c8): prepara o sistema de particulas e inicia a animacao.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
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
typedef struct Sys { s32 on; s32 id; } Sys;
typedef struct SpellMindBomb {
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
    s32 len;                /* 0x30 */
    Sys sys;                /* 0x34: sistema de particulas */
    char mat[0x30];         /* 0x3C */
    s32 ev;                 /* 0x6C */
    void *anim;             /* 0x70 */
    s32 started;            /* 0x74 */
    s32 release;            /* 0x78 */
    s32 done;               /* 0x7C */
} SpellMindBomb;
typedef SpellMindBomb Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003B9CB0[], D_003DCBD0[], D_003DCBE8[];

extern CheatLevel D_003F7F60;
extern s32 D_003F6DEC;
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void *lump_get_entry(void *, char *, s32);
extern void Spell_construct(Self *, s32, Owner *, Def *, s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00383760(Sys *, V3 *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline void sys_init(Sys *s) { s->on = 0; s->id = 0; }

SpellMindBomb *SpellMindBomb_construct(SpellMindBomb *self, s32 a1, s32 a2, s32 lv, Owner *owner, Def *def)
{
    V3 at;
    V3 up;

    Spell_construct(self, lv, owner, def, 1);
    self->vt = (VE *)D_003B9CB0;
    self->len = 0;
    sys_init(&self->sys);
    lib_memset(self->mat, 0, 0x30);
    v3_set(&at, 0.0f, 0.0f, 0.0f);
    v3_set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(&self->sys, &at, &up);
    self->ev = 0;
    self->anim = 0;
    self->anim = lump_get_entry(self->o->names[0], self->o->f3DC ? D_003DCBD0 : D_003DCBE8, 1);
    if (self->anim) {
        FUN_00106a88(0.5f, &self->o->pool, self->anim, 0x806);
        self->len = FUN_001085f8(self->anim);
    }
    self->ev = D_003F6DEC;
    self->started = 0;
    self->release = 0;
    self->done = 0;
    return self;
}
