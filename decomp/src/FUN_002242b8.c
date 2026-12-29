/* FUN_002242b8: onda do SpellPolymorph: o raio cresce, transforma os inimigos alcancados (FUN_001e70d0) ate o
   limite do poder e solta particulas na borda. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8CF8, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

/* luz ligada na grade do cenario */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellPolymorph (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 onda */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    Light light;            /* 0x3C */
    f32 radius;             /* 0x78 */
    s32 hits;               /* 0x7C */
} Spell;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Spell *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

#define VALUE(s, stat) power_value(&(s)->def->info, stat, D_003A9DE8[(u8)get_level(s)])

extern f32 D_003F8CF8;
extern s32 D_003FB404;
extern V3 D_004D5838;
extern char D_003D8E40[], D_003D8ED0[], D_003F89B8[];
extern char D_006C5E00[], D_006C5E58[];

extern f32 sqrtf(f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Owner **, s32);
extern s64 actor_get_flags(Owner *);
extern void *Power_EffectPolymorph_type(void);
extern s32 spell_polymorph_cast(void *, s32, s32, f32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline s32 o_98(void *o) { VE *e = VENT(o, 0x98); return ((PFI)e->f)((char *)o + e->d); }

static inline s32 l_find(void *l)
{
    VE *e = VENT(l, 0x20);
    char *q = (char *)l + e->d;

    return ((s32 (*)(void *, void *))e->f)(q, Power_EffectPolymorph_type());
}

static inline void l_70(void *l, f32 t)
{
    VE *e = VENT(l, 0x70);

    ((void (*)(void *, f32))e->f)((char *)l + e->d, t);
}

static inline u32 rnd(Spell *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

void FUN_002242b8(Spell *self)
{
    V3 pos;
    V3 lo;
    V3 hi;
    V3 d;
    Owner *list[32];
    V3 p;
    V3 v;
    s64 mask;
    s32 i, n, ang;

    n = (s32)VALUE(self, D_003D8E40);
    self->radius += 5.0f;
    if (self->time >= D_003FB404)
        return;
    if (D_003F8CF8 < self->radius) {
        self->radius = D_003F8CF8;
        return;
    }
    pos = *o_pos(self->obj);
    pos.z += 20.0f;
    mask = ((s64)0xB802 << 22) | 0x200;
    FUN_00181bb8(&mask);
    v3_set(&d, self->radius, self->radius, self->radius);
    v3_sub(&lo, &pos, &d);
    v3_add(&hi, &pos, &d);
    FUN_00182890(&lo, &hi, list, 32);
    FUN_00181bd0();
    for (i = 0; list[i] && self->hits < n; i++) {
        Owner *o = list[i];

        if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
            v3_sub(&d, o_pos(o), &pos);
            if (sqrtf(d.x * d.x + d.y * d.y) < self->radius && !l_find(o_150(o)) && !(o_98(o) & 2)) {
                s32 t = (s32)(VALUE(self, D_003D8ED0) * 60.0f);

                if (spell_polymorph_cast(o, 10, t, fmax_(0.1f, VALUE(self, D_003F89B8)))) {
                    FUN_00163408(0.0f, 0.0f, o, self->obj, 0x8000020, 0, 0, 0, 0);
                    l_70(o_150(o), 0.25f);
                    self->hits++;
                }
            }
        }
    }
    for (ang = 0; ang <= 0xFFFD; ang += 0x288) {
        v3_set(&d, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        v3_mul(&v, &d, self->radius);
        v3_add(&p, &pos, &v);
        if (rnd(self) % 100 < 10)
            particle_add(D_006C5E00, &p, &D_004D5838, 0.0f);
        if (rnd(self) % 100 < 50) {
            v3_mul(&v, &d, 15.0f);
            v3_add(&p, &p, &v);
            particle_add(D_006C5E58, &p, &D_004D5838, 0.0f);
        }
    }
}
