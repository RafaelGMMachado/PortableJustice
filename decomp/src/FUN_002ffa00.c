#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
#define POS(o) VC(V3 *, o, 0x8)

typedef struct Node { struct Node *next; char p4[8]; void *obj; } Node;
typedef struct Self { char *vt; s16 ang; char p6[0xE6]; s32 timer; } Self;
typedef union Slot { V3 v; Node *list; f32 pad[4]; } Slot;

extern s32 D_003F736C;
extern struct { u32 v; } D_003F7278;
extern s32 D_003F7EA8;
extern char D_006CCE88[], D_006CCEE0[], D_006CCF38[];
extern V3 D_004D5838;

extern void FUN_00300fc8(void *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, f32, s16, f32, f32, s64, void *, void *, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, void *, void *, s32, s32, s32);
#endif
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 effect_on_fire_add(void *, s32, void *);
extern void list_free_all(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(void *);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline f32 frnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.v >> 16) * (1.0f / 65536.0f);
}
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_dir(V3 *v)
{
    V3 *w = v;

    v3_set(v, rnd1(), rnd1(), rnd1());
    v3_mul(w, rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z));
    return w;
}

void FUN_002ffa00(Self *self)
{
    Slot s[10];
    f32 h, r;
    s32 i;

    if (self->timer < 0)
        self->timer = 600;
    if (--self->timer == 0)
        FUN_00300fc8(self);
    if (D_003F736C % 10 == 0) {
        s32 n = 1;
        s32 ang = VC(s32, self, 0x18);

        for (; n >= 0; n--) {
            s64 lock;
            Node *e;

            s[0].list = 0;
            lock = ((s64)0x8002 << 22) | 0x200;
            FUN_00181bb8(&lock);
            s[1].v = *POS(self);
            FUN_00322348(&s[1].v, 136.0f, ang, -1.0f, VC(f32, self, 0x28), (s64)0xA000 << 20, &s[0].list, 0, 0, 0, 0);
            FUN_00181bd0();
            for (e = s[0].list; e; e = e->next) {
                void *o = e->obj;

                FUN_00163408(30.0f, 30.0f, o, self, 0x30, 0, 0, 0, 0);
                effect_on_fire_add(o, 0x78, 0);
            }
            ang += 0x8000;
            list_free_all(&s[0].list);
        }
    }
    s[0].v = *POS(self);
    v3_set(&s[2].v, FUN_00142d50(self->ang), -FUN_00142c98(self->ang), 0.0f);
    v3_set(&s[3].v, FUN_00142c98(self->ang), FUN_00142d50(self->ang), 0.0f);
    h = VC(f32, self, 0x38) * 0.925f;
    r = VC(f32, self, 0x28) * 0.525f;
    D_003F7EA8 = 0;
    s[5].v = s[2].v;
    v3_set(&s[4].v, s[5].v.x * -6.892f, s[5].v.y * -6.892f, s[5].v.z * -6.892f);
    v3_add(&s[0].v, &s[0].v, &s[4].v);
    for (i = 0; i < 12; i++) {
        f32 z = FUN_00188c88(self) * h;

        v3_scale(&s[6].v, &s[2].v, (FUN_00188c88(self) * 2.0f + -1.0f) * r);
        v3_add(&s[4].v, &s[0].v, &s[6].v);
        s[4].v.z += z;
        particle_add(D_006CCE88, &s[4].v, &D_004D5838, 0.0f);
        if (i & 3) {
            v3_scale(&s[6].v, &s[3].v, 100.0f);
            particle_add(D_006CCEE0, &s[4].v, &s[6].v, 0.0f);
            v3_neg(&s[7].v, &s[6].v);
            s[6].v = s[7].v;
            particle_add(D_006CCEE0, &s[4].v, &s[6].v, 0.0f);
            s[8].v = *rand_dir(&s[9].v);
            v3_scale(&s[7].v, &s[8].v, 35.0f);
            v3_addto(&s[6].v, &s[7].v);
            v3_norm(&s[6].v);
            s[7].v = s[6].v;
            v3_mul(&s[6].v, 100.0f);
            particle_add(D_006CCEE0, &s[4].v, &s[6].v, 0.0f);
            v3_neg(&s[7].v, &s[6].v);
            s[6].v = s[7].v;
            particle_add(D_006CCEE0, &s[4].v, &s[6].v, 0.0f);
            v3_scale(&s[7].v, &s[3].v, 100.0f);
            s[6].v = s[7].v;
            particle_add(D_006CCF38, &s[4].v, &s[6].v, 0.0f);
            v3_neg(&s[7].v, &s[6].v);
            s[6].v = s[7].v;
            particle_add(D_006CCF38, &s[4].v, &s[6].v, 0.0f);
        }
    }
    D_003F7EA8 = 1;
}
