/* FUN_00204118: atualiza o ataque carregado da arma: quando a animação de preparo termina, aplica a área,
 * o dano (com crítico sorteado) e o tremor; depois espera a animação acabar. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct Clip {
    char p00[4];
    s32 len;                /* 0x04 */
} Clip;

typedef struct Track {
    Clip *clip;             /* 0x00 */
    char p04[0x14];
    f32 time;               /* 0x18 */
    char p1C[4];
} Track;

typedef struct Player {
    char p00[4];
    s8 n;                   /* 0x04 */
    char p05[3];
    Track t[1];             /* 0x08 */
} Player;

typedef struct Fx {
    char p000[0x390];
    V3 v;                   /* 0x390 */
} Fx;

typedef struct Hit {
    char p00[0xC];
    void *body;             /* 0x0C */
} Hit;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p004[0xA8 - 4];
    char pool[4];           /* 0x0A8 */
    char p0AC[0x1B4 - 0xAC];
    Hit *hit;               /* 0x1B4 */
    char p1B8[0x3DC - 0x1B8];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x49C - 0x3E0];
    Fx *fx;                 /* 0x49C */
} Owner;

typedef struct Info {
    char p00[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Stats {
    char p000[0x100];
    char pos[0x208];        /* 0x100 */
    Info info;              /* 0x308 */
} Stats;

typedef struct Charge {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Stats *st;              /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x2C - 0x14];
    char *vt;               /* 0x2C */
    char p30[4];
    s32 anim;               /* 0x34 */
    char p38[4];
    f32 amount;             /* 0x3C */
    char p40[0xC];
    void *slots;            /* 0x4C */
    s32 fired;              /* 0x50 */
    char p54[8];
    f32 bonus;              /* 0x5C */
} Charge;

typedef struct CheatLevel {
    s32 n;
} CheatLevel;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *);

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E50[], D_003F89A8[], D_003F8980[];
extern char D_006C4E90[];

extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
#ifdef __mips__
extern void FUN_001c9ed0(void *, s32, s64, s32, f32, f32, f32);
#else
extern void FUN_001c9ed0(void *, s32, TargetMask, s32, f32, f32, f32);
#endif
extern f32 FUN_0019f790(void *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_001c83f8(void *, void *, u32, s32, f32, f32);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_00204600(void *, void *);
extern void FUN_001894d0(V3 *, void *, s32);
extern void FUN_001292c0(void *, V3 *, s32, s32, void *, s32, f32, f32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_002038c0(void *, f32);

static inline VE *v_entry(void *o, s32 off)
{
    return (VE *)(*(char **)o + off);
}

static inline f32 o_radius(void *o)
{
    VE *e = v_entry(o, 0x28);

    return ((PFF)e->f)((char *)o + e->d);
}

static inline void *o_120(void *o)
{
    VE *e = v_entry(o, 0x120);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline void *m_40(void *o)
{
    VE *e = v_entry(o, 0x40);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline void *m_58(void *o)
{
    VE *e = v_entry(o, 0x58);

    return ((PFP)e->f)((char *)o + e->d);
}

/* chamada virtual do próprio objeto: o vptr fica em 0x2C */
static inline void self_10(Charge *s)
{
    VE *e = (VE *)(s->vt + 0x10);

    ((PFV)e->f)((char *)s + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 irand(Charge *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Charge *r)
{
    return irand(r) * (1.0f / 65536.0f);
}

/* Nível da arma: o global de teste vale só de 1 a 5. */
static inline s32 level(Charge *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(Charge *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline f32 anim_frac(Player *p)
{
    s32 i = p->n - 1;

    return p->t[i].time / (f32)p->t[i].clip->len;
}

void weapon_charged_attack_update(Charge *self)
{
    V3 v;

    if (!self->fired && self->anim != 0 && !FUN_00108860(self->o->pool, self->slots, self->anim, 1)) {
        Owner *o;
        f32 r;
        f32 r2;

        self->anim = FUN_00108660(self->slots, 3, 0.78333336f);
        o = self->o;
        r = o_radius(o);
        r2 = o_radius(self->o) * 4.0f;
        FUN_001c9ed0(o, self->o->f3DC, (s64)0x9000 << 21, 0, r, r2, 180.0f);
        if (self->o->hit != 0) {
            f32 dmg;
            f32 crit;
            u32 flags;

            dmg = FUN_0019f790(self);
            dmg = dmg * self->bonus + dmg;
            flags = 0x50000020;
            crit = stat(self, D_003D8E50);
            if (frand(self) < stat(self, D_003F89A8))
                flags = 0x50000820;
            FUN_001c83f8(self->o, self->o->hit->body, flags, 0, dmg, dmg + crit * dmg);
            FUN_001acd30(self->o->hit->body, self->o, self->st->pos);
        }
        /* o ternário direto no argumento: por um inline o desvio sai diferente */
        if (FUN_00204600(self, self->o->hit ? self->o->hit->body : 0) != 0 || self->o->hit != 0) {
            f32 t;

            t = stat(self, D_003F8980) * 15.0f;
            FUN_001894d0(&v, self->o, 1);
            FUN_001292c0(self->o, &v, 500, 2, D_006C4E90, 0, t, 9.0f);
            FUN_0015ead0(0, self->amount * 15.0f + 5.0f + level(self) * 3.0f);
        }
        self->fired = 1;
    } else if (self->fired && self->anim != 0 && !FUN_00108860(self->o->pool, self->slots, self->anim, 1)) {
        if (self->o->f3DC == 0 && self->o->fx != 0) {
            v.x = 0.0f;
            v.y = 0.4f;
            v.z = 0.85f;
            self->o->fx->v = v;
        }
    }
    if (!self->fired)
        FUN_002038c0(self, self->amount);
    if (anim_frac(m_58(m_40(o_120(self->o)))) > 0.9f) {
        if (self->o->fx != 0) {
            v3_set(&v, 0.0f, 0.0f, 0.0f);
            self->o->fx->v = v;
        }
        self_10(self);
    }
}
