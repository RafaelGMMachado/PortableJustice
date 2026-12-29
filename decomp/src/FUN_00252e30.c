/* FUN_00252e30 (irmã: FUN_00252e30): área do ataque carregado: monta a caixa em volta do dono, busca os alvos e aplica o dano em cada um (menos no já atingido). Devolve se acertou alguém. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct Owner {
    char *vt;               /* 0x000 */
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
    char p00[8];
    s32 level;              /* 0x08 */
    Stats *st;              /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x5C - 0x14];
    f32 bonus;              /* 0x5C */
} Charge;

typedef struct CheatLevel {
    s32 n;
} CheatLevel;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E50[], D_003F8980[];
extern struct { s64 v; } D_003F7D88;

extern void *lib_memset(void *, s32, s32);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_00182890(BYREF(V3), BYREF(V3), Owner **, s32);
extern f32 FUN_0019f848(Charge *);
extern void FUN_001894d0(V3 *, Owner *, s32);
extern void FUN_001acd30(Owner *, Owner *, void *);
extern void FUN_00163408(f32, f32, Owner *, Owner *, u32, s32, f32 *, s32 *, V3 *);

/* abs.s por asm, como o min.s/max.s do jogo: não deixa o sched passar o load da vtable à frente. */
static inline f32 fabs_s(f32 a)
{
    f32 r;

#ifdef __mips__
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
#else
    r = __builtin_fabsf(a);
#endif
    return r;
}

static inline VE *v_entry(void *o, s32 off)
{
    return (VE *)(*(char **)o + off);
}

static inline V3 *o_pos(void *o)
{
    VE *e = v_entry(o, 0x8);

    return (V3 *)((PFP)e->f)((char *)o + e->d);
}

static inline f32 o_tall(void *o)
{
    VE *e = v_entry(o, 0x38);

    return ((PFF)e->f)((char *)o + e->d);
}

static inline void *o_130(void *o)
{
    VE *e = v_entry(o, 0x130);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline s32 m_50(void *o)
{
    VE *e = v_entry(o, 0x50);

    return ((PFI)e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void v3_sub(V3 *v, V3 *o)
{
    v->x -= o->x;
    v->y -= o->y;
    v->z -= o->z;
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

static inline s32 above(f32 d, f32 h)
{
    return d > h;
}

static inline void v3_copy(V3 *d, V3 *s)
{
    *d = *s;
}

s32 FUN_00252e30(Charge *self, Owner *skip)
{
    Owner *list[40];
    V3 lo;
    V3 hi;
    V3 ext;
    V3 r0;
    V3 r1;
    s64 saved;
    f32 range;
    f32 dmg;
    f32 dmg2;
    Owner **p;
    s32 hits = 0;

    lib_memset(list, 0, sizeof(list));
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    v3_copy(&hi, o_pos(self->o));
    v3_copy(&lo, &hi);
    range = stat(self, D_003F8980);
    v3_set(&r0, 12.0f, 12.0f, 12.0f);
    v3_mul(&ext, &r0, range);
    v3_sub(&lo, &ext);
    v3_set(&r1, 12.0f, 12.0f, 12.0f);
    v3_mul(&ext, &r1, range);
    v3_add(&hi, &ext);
    saved = D_003F7D88.v;
    D_003F7D88.v = (((s64)0xA002 << 17) | 0x8010) << 5;
    FUN_00182890(BYREF_ARG(lo), BYREF_ARG(hi), list, 0x28);
    D_003F7D88.v = saved;
    dmg = FUN_0019f848(self);
    dmg = dmg * self->bonus + dmg;
    dmg2 = dmg + stat(self, D_003D8E50) * dmg;
    for (p = list; *p; p++) {
        Owner *t = *p;

        if (t && t != skip && !m_50(o_130(t))) {
            f32 z;

            z = o_pos(t)->z + o_tall(t) * 0.5f;
            FUN_001894d0(&ext, self->o, 1);
            if (!above(fabs_s(z - ext.z), o_tall(self->o))) {
                hits++;
                FUN_001acd30(t, self->o, self->st->pos);
                FUN_00163408(dmg, dmg2, t, self->o, 0x10000060, 0, 0, 0, 0);
            }
        }
    }
    return hits > 0;
}
