/* FUN_00300210: estado de um inimigo que emite uma onda à frente: fere e empurra quem está no cone, com alfa conforme
 * a distância, e solta partículas em volta do corpo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Ent {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0xE6];
    s32 time;               /* 0x0EC */
    char pF0[0x278];
    s32 player;             /* 0x368 */
} Ent;

typedef struct Node { struct Node *next, *prev; char p8[4]; Ent *obj; } Node;
typedef struct List { Node *head; } List;

typedef struct Player {     /* 0xB8 */
    char p0[0x70];
    void *pad;              /* 0x70 */
    char p74[0x44];
} Player;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define VFLT(o, off) VCALL(PFF, o, off)

extern s32 D_003F7EA8;
extern struct { u32 seed; } D_003F7278;
extern V3 D_004D5838;
extern Player D_006C2D60[];
extern char D_006CCD80[], D_006CCDD8[], D_006CCE30[];

extern void FUN_00300fc8(Ent *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, f32, s16, f32, f32, s64, List *, void *, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, List *, void *, s32, s32, s32);
#endif
extern void list_free_all(List *);
extern s64 actor_get_flags(void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 FUN_001ccca8(s32);
extern void FUN_00181ce8(void *);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern f32 FUN_00188c88(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 sqrtf(f32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 rnd_range(Ent *o, f32 a, f32 b) { return FUN_00188c88(o) * (b - a) + a; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *a)
{
    V3 *v = a;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

/* cor com o alfa trocado */
static inline u32 Pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 Rgba(u32 c, u32 a) { return Pack(c, c >> 8, c >> 16, a); }

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { union { V3S s[7]; List list; } u; s64 mask; } Frame;
#define S(off) (fr.u.s[(off) >> 4].v)

static inline V3 *v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); return r; }

void FUN_00300210(Ent *self)
{
    Frame fr;
    Node *n;
    s32 i;
    s32 j;
    f32 h, r;
    s32 ang;

    if (self->time < 0)
        self->time = 600;
    if (--self->time == 0)
        FUN_00300fc8(self);
    D_003F7EA8 = 0;
    ang = VCALL(PFI, self, 0x18);
    fr.u.list.head = 0;
    fr.mask = 0x2000800200LL;
    FUN_00181bb8(&fr.mask);
    S(0x10) = *POS(self);
    FUN_00322348(&S(0x10), 120.0f, ang, 120.0f, 0.0f, 0xA00000000LL, &fr.u.list, 0, 0, 0, 0);
    FUN_00181bd0();
    for (n = fr.u.list.head; n; n = n->next) {
        Ent *e = n->obj;
        f32 rad, dist, k, t;

        v3_dif(&S(0x10), POS(self), POS(e));
        rad = VFLT(e, 0x28) + 17.0f;
        dist = sqrtf(S(0x10).x * S(0x10).x + S(0x10).y * S(0x10).y);
        k = 1.1f;
        if (actor_get_flags(e) & 0x100000)
            k = 0.5f;
        if (dist < rad) {
            FUN_00163408(VFLT(VCALL(PFP, e, 0x148), 0x58) * k, VFLT(VCALL(PFP, e, 0x148), 0x58) * k, e, self, 0xA0, 0, 0,
                         0, &D_004D5838);
            if (actor_get_flags(e) & 0x100000)
                self->time = 1;
        }
        t = 1.0f - (dist - rad) / 120.0f;
        if (t > 0.0f) {
            if (t > 1.0f)
                t = 1.0f;
            if ((actor_get_flags(e) & 0x100000) && FUN_001ccca8(e->player)) {
                char *o = D_006C2D60[e->player].pad;

                ((void (*)(void *, V3 *, f32))VENT(o, 0x68)->f)(o + VENT(o, 0x68)->d, v3_neg(&S(0x20), &S(0x10)), 0.4f);
            }
            if (!(actor_get_flags(e) & 0x10))
                FUN_00181ce8(e);
            v3_scale(&S(0x10), t * 2.75f);
            {
                u32 c = VCALL(PFI, VCALL(PFP, e, 0x138), 0x50);
                char *m = VCALL(PFP, e, 0x138);
                VE *v = VENT(m, 0x58);

                ((void (*)(void *, u32))v->f)(m + v->d, Rgba(c, (s32)(t * 255.0f)));
            }
            FUN_00186828(e, &S(0x10), 0, 0, 0, 0);
        }
    }
    list_free_all(&fr.u.list);

    S(0x00) = *POS(self);
    h = VFLT(self, 0x38) * 0.925f;
    r = VFLT(self, 0x28) * 0.525f;
    S(0x00).z += VFLT(self, 0x38) * 0.5f;
    for (i = 0; i < 30; i++) {
        f32 spd = FUN_00188c88(self) * 10.0f + 10.0f;

        v3_set(&S(0x50), srnd(), srnd(), srnd());
        v3_norm(&S(0x40), &S(0x50));
        v3_mul(&S(0x30), &S(0x40), spd);
        v3_dif(&S(0x40), &S(0x00), &S(0x30));
        particle_add(D_006CCE30, &S(0x40), &S(0x30), 0.0f);
    }
    for (i = 0; i < 70; i++) {
        f32 spd = FUN_00188c88(self) * 30.0f + 30.0f;

        v3_set(&S(0x60), srnd(), srnd(), srnd());
        v3_norm(&S(0x40), &S(0x60));
        v3_mul(&S(0x30), &S(0x40), spd);
        v3_dif(&S(0x40), &S(0x00), &S(0x30));
        particle_add(D_006CCDD8, &S(0x40), &S(0x30), 0.0f);
    }
    S(0x00) = *POS(self);
    {
        f32 c = FUN_00142d50(self->yaw);
        f32 s = FUN_00142c98(self->yaw);

        v3_set(&S(0x30), c, -s, 0.0f);
    }
    S(0x50) = S(0x30);
    v3_mul(&S(0x40), &S(0x50), -6.892f);
    v3_sum(&S(0x00), &S(0x00), &S(0x40));
    for (j = 0; j < 12; j++) {
        f32 dz = FUN_00188c88(self) * h;
        f32 k = (FUN_00188c88(self) * 2.0f + -1.0f) * r;

        v3_mul(&S(0x50), &S(0x30), k);
        v3_set(&S(0x40), S(0x00).x + S(0x50).x, S(0x00).y + S(0x50).y, S(0x00).z + S(0x50).z + dz);
        particle_add(D_006CCD80, &S(0x40), &D_004D5838, 0.0f);
    }
    D_003F7EA8 = 1;
}
