/* FUN_001d7c78: quadro de um golpe do herói: vira para o alvo antes do impacto, anda com a animação e, no quadro do
 * impacto, calcula o dano no alvo ou procura uma parede à frente para marcar. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

__asm__(".extern D_003FB228, 4");
__asm__(".extern D_003F88A0, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
typedef union VK { V3 v; Key k; } VK;

struct VE { s16 d; s16 i; void *f; };
struct Node { struct Node *next; char p4[8]; char *fC; };
struct Anim { void *f0; void *f4; };
struct Tab { s32 w; char p4[0x50]; s32 f54; s32 f58; char p5C[0x10]; void *f6C; char p70[0x48]; };
struct Cam { char p[0x5AC]; };
struct Rng { u32 seed; };

struct Obj {
    char *vt;
    s16 ang;                /* 0x004 */
    char p6[0x1AE];
    struct Node *f1B4;
    char p1B8[0xA8];
    struct Anim *f260;
    char p264[0x104];
    s32 f368;
    char p36C[0x60];
    s32 f3CC;
};

struct Self {
    struct Obj *obj;
    char p4[0x10];
    s32 f14;                /* quadro do impacto */
    s32 f18;                /* tipo do golpe */
    s32 f1C;                /* quadro em que começou */
    s32 f20;
    s32 f24;
};

/* Consulta de colisão entre dois pontos. */
typedef struct Hit {        /* 0x78 */
    V3 a;
    f32 fC;
    V3 b;
    f32 f1C;
    V3 p20;
    V3 p2C;
    V3 p38;
    V3 p44;
    V3 p50;
    V3 p5C;
    char p68[0xC];
    f32 f74;
} Hit;

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef char *(*PFP)(void *);
typedef s32 (*PFII)(void *, s32);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define BIT34 (((s64)0x8000) << 19)
#define BIT3436 (((s64)0xA000) << 21)
#define FL(o) FUN_00188fc8(o)

extern f32 sqrtf(f32);
extern s32 FUN_00111718(void *);
extern void FUN_001252a0(void *, void *, void *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 FUN_0014b6e0(void *);
extern void *FUN_0014b710(V3 *, V3 *, s16, s32, f32);
extern void gads_manager_create(void);
extern void FUN_00174ae0(void *);
extern s32 player_is_present(s32);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern s64 actor_get_flags(void *);
extern Key *string_key_make(Key *, char *);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
extern s32 FUN_001b5600(s32, Hit *);
extern s32 FUN_001bf208(void *);
extern void FUN_001bf3a8(void *, s16 *, f32 *, s32, s32);
extern s16 FUN_001bf778(s32);
extern void FUN_001c4c88(void *, s16);
extern void FUN_001c4df8(void *);
extern void FUN_001c5118(struct Obj *, V3 *, s32 *);
extern s32 FUN_001c5478(struct Obj *, s32, void *, V3 *);
extern s32 FUN_001c7b58(void *, void *, s32, f32, V3 *);
extern s32 FUN_001c8be8(void *, f32);
extern char *FUN_001c9c40(void *, s32);
extern void FUN_001ca228(void *, f32);
extern s32 FUN_001ca4f0(void *);
extern s32 FUN_001ccca8(s32);
extern void *player_pad_input(s32);
extern void FUN_001cd850(void *, s32);
extern s32 lib_fixunssfsi(f32);

extern s32 D_003F736C;
extern s32 D_003F7368;
extern struct Rng D_003F7278;
extern char **D_003F7540;
extern s8 D_003F7D52;
extern s32 D_003FABF4;
extern s32 D_003FB228;
extern void *D_003F88A0;
extern char D_003D83F0[];
extern char D_003F8898[];
extern char D_004C0120[];
extern struct Tab D_006C2D60[];
extern struct Cam D_006C1DF8[];
extern Hit D_006C3308;

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline f32 v3dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

#ifdef __mips__
static inline f32 fmin_(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 fmin_(f32 a, f32 b) { return a < b ? a : b; }
#endif

static inline void hit_init(Hit *h)
{
    v3zero(&h->a);
    h->fC = 0.0f;
    v3zero(&h->b);
    h->f1C = 0.0f;
    v3zero(&h->p20);
    v3zero(&h->p2C);
    v3zero(&h->p38);
    v3zero(&h->p44);
    v3zero(&h->p50);
    v3zero(&h->p5C);
}

static inline char **mgr(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}

#define QUERY(off, a, b, c, x, y, z) ({ \
    char **m_ = mgr(); \
    struct VE *e_ = VENT(m_, off); \
    char *self_ = (char *)m_ + e_->d; \
    FUN_001a74d8(a, x); \
    FUN_001a74d8(b, y); \
    FUN_001a74d8(c, z); \
    ((PFM)e_->f)(self_, a, b, c); })

static inline u32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)irand() * 1.52587890625e-05f;
}

void FUN_001d7c78(struct Self *s)
{
    V3 p;           /* 0x00 */
    VK u10;         /* 0x10 */
    VK u20;         /* 0x20 */
    VK u30;         /* 0x30 */
    s16 turn[8];    /* 0x40: só [0] é usado; o tamanho reserva a vaga do quadro */
    V3 end;         /* 0x50 */
    V3 dir;         /* 0x60 */
    Hit hit;        /* 0x70 */
    V3 from;        /* 0xF0 */
    s32 zero;       /* 0x100 */
    f32 chance;     /* 0x104 */
    struct Obj *o = s->obj;
    struct Node **list = &o->f1B4;
    s32 idx = o->f368;
    struct Tab *tab = &D_006C2D60[idx];
    s32 dt = D_003F736C - s->f1C;
    s32 fire;
    char *tgt;

    if (!*list)
        FUN_001ca228(o, 0.0f);
    if (*list && dt > s->f14 - 20 && dt < s->f14) {
        f32 dy;
        s16 a;

        p = *POS((*list)->fC);
        dy = p.y - POS(s->obj)->y;
        a = FUN_00142d70(dy, p.x - POS(s->obj)->x);
        {
            char *self = (char *)s->obj;
            struct VE *e = VENT(self, 0x20);

            ((PFII)e->f)(self + e->d, a);
        }
    }
    FUN_001c5478(s->obj, 4, player_pad_input(s->obj->f368), 0);
    VRET(PFR, &p, VCALL(PFP, s->obj, 0x118), 0x28);
    if (D_003FABF4 >= 2) {
        zero = 0;
        FUN_001c5118(s->obj, &p, &zero);
    }
    FUN_00186828(s->obj, &p, 0, 0, 0, 0);
    FUN_001c8be8(s->obj, 1.0f);
    if (!D_003F7D52) {
        fire = dt == s->f14;
    } else {
        fire = dt == 0;
        if (player_is_present(idx))
            FL(s->obj);
    }
    if (!fire)
        return;
    tgt = 0;
    if (FUN_001ca4f0(s->obj) == 1 || FUN_001ca4f0(s->obj) == 4) {
        if (s->obj->f1B4)
            tgt = s->obj->f1B4->fC;
    } else
        tgt = FUN_001c9c40(s->obj, s->f24);
    if (tgt) {
        s32 fl = 0x4000000;
        s16 ang = 0;
        s32 b34;
        s32 crit;
        s32 ok;

        chance = -1.0f;
        turn[0] = 0;
        b34 = (FL(tgt) & BIT34) != 0;
        if (QUERY(0x78, &u10.k, &u20.k, &u30.k, D_003D83F0, *(char **)(tgt + 0x2C), D_003F8898))
            chance = 0;
        if (s->f18 == 1) {
            if (FUN_00111718(D_004C0120))
                fl = 0x10000000;
            if (!b34)
                FUN_001bf3a8(&D_006C1DF8[idx], turn, &chance, 0, s->f18);
            if (!s->obj->f3CC && (FL(tgt) & BIT3436))
                ang = b34 ? -FUN_001bf778(1) : FUN_001bf778(1);
        } else if (s->f18 == 2) {
            FUN_001cd850(s->obj, 1);
            if (!b34)
                FUN_001bf3a8(&D_006C1DF8[idx], turn, &chance, 1, s->f18);
            fl = 0x8000000;
            if (FUN_00111718(D_004C0120))
                fl = 0x10000000;
            if (!s->obj->f3CC && (FL(tgt) & BIT3436))
                ang = b34 ? -FUN_001bf778(2) : FUN_001bf778(2);
        }
        if (FUN_001ccca8(s->obj != D_006C2D60[0].f6C))
            ang = (f32)ang * 0.6f;
        crit = 0;
        if (!b34) {
            crit = FUN_001bf208(&D_006C1DF8[idx]);
            if (crit)
                fl |= 0x800;
        }
        if (s->obj->f3CC) {
            fl |= 0x10000000;
            turn[0] *= 3;
            FUN_001c4df8(s->obj);
        } else if (ang)
            FUN_001c4c88(s->obj, ang);
        tab->f54 = turn[0];
        tab->f58 = (f32)turn[0] + frand() * 0.1f * (f32)turn[0];
        if (-1.0f < chance) {
            u32 r = D_003F736C * 0x19660D + 0x3C6EF35F;

            r = r * 0x19660D + 0x3C6EF35F;
            r = r * 0x19660D + 0x3C6EF35F;
            if ((f32)(s32)(r >> 16) * 1.52587890625e-05f < chance)
                fl |= 0x100;
        }
        ok = FUN_001c7b58(s->obj, tgt, fl, 0.0f, 0);
        if (!b34) {
            s32 kind;

            if (FUN_00111718(D_004C0120))
                kind = 2;
            else if (crit)
                kind = 3;
            else
                kind = s->f18 == 2 ? 2 : 0;
            if (ok)
                FUN_001252a0(s->obj, tgt, s->obj->f260[s->f24].f0, kind);
        }
        if (FL(tgt) & 0x800000)
            FUN_00174ae0(*list);
    } else {
        s32 ang;

        u10.v = *POS(s->obj);
        v3zero(&end);
        v3zero(&dir);
        ang = s->obj->ang;
        dir.x = FUN_00142c98(ang);
        dir.y = FUN_00142d50(ang);
        dir.z = 0.0f;
        end.x = u10.v.x + dir.x * 50.0f;
        end.y = u10.v.y + dir.y * 50.0f;
        end.z = u10.v.z + 50.0f + (f32)(s32)(irand() % 20) - 10.0f;
        if (!D_003FB228) {
            hit_init(&D_006C3308);
            D_003FB228 = 1;
        }
        hit_init(&hit);
        v3set(&from, u10.v.x, u10.v.y, u10.v.z + 50.0f);
        hit.a = from;
        hit.b = end;
        if (FUN_001b5600(D_003F7368, &hit)) {
            if (v3dist(&D_006C3308.p20, &hit.p20) > 12.0f || !FUN_0014b6e0(D_003F88A0))
                D_003F88A0 = FUN_0014b710(&hit.p2C, &hit.p38, irand(), 21, fmin_(hit.f74, 12.0f));
            D_006C3308 = hit;
            FUN_001ad6f8(&hit.p20, 1, 0, 4, 0, 0, 5.0f);
        }
    }
}
