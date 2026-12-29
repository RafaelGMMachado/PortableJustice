#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectShapeShift::~EffectShapeShift: devolve o corpo e as animacoes do heroi. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

typedef struct Anim { s32 a; s32 b; } Anim;
typedef struct Actor {
    char *vt;
    char p4[0x68];
    s32 f6C;                /* 0x06C */
    char p70[0x38];
    char mix[0x1B8];        /* 0xA8 */
    Anim *anim;             /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x14];
    s32 f3F4;               /* 0x3F4 */
    char p3F8[0xA4];
    s32 f49C;               /* 0x49C */
    char p4A0[0x258];
    char f6F8[0x138];       /* 0x6F8 */
    void *glow;             /* 0x830 */
} Actor;
typedef struct Shift {
    s32 f0;
    H h;
    char *vt;               /* 0x008 */
    Actor *owner;           /* 0x00C */
    Anim anim[107];         /* 0x010 */
    char p368[8];
    s32 start;              /* 0x370 */
    s32 end;                /* 0x374 */
    s32 f378[4];            /* 0x378 */
    char p388[8];
    f32 f390;               /* 0x390 */
    f32 f394;               /* 0x394 */
    s32 f398;               /* 0x398 */
    s32 f39C;               /* 0x39C */
    s32 f3A0;               /* 0x3A0 */
    char p3A4[4];
    s32 f3A8;               /* 0x3A8 */
    s32 f3AC;               /* 0x3AC */
    char name[0x40];        /* 0x3B0 */
    f32 time;               /* 0x3F0 */
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
    s32 f3FC;               /* 0x3FC */
    s32 f400;               /* 0x400 */
} Shift;

typedef struct Slot { char b[0x5AC]; } Slot;
extern char D_003B8830[];
extern Slot D_006C1DF8[];
extern char D_003D9990[];
extern char D_006C3E00[];
extern void Effect_destroy(Shift *, s32);
extern void FUN_0017b3b0(void *);
extern void *EffectPlayerRegenerate_type(void);
extern void FUN_001be448(Slot *);
extern s32 FUN_001c0498(s32);
extern void FUN_001c31a8(s32);
extern void *lump_get_entry(s32, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, s32 *, s32, f32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001d2bd0(void *, s32);
extern s64 actor_get_flags(void *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}

typedef struct Item { char p0[0x34]; f32 f34; } Item;
static inline Item *find_item(void *a)
{
    char *o = VC(char *, a, 0x150);
    VE *e = VENT(o, 0x20);
    char *t = o + e->d;

    return ((Item *(*)(void *, void *))e->f)(t, EffectPlayerRegenerate_type());
}

/* solta uma faisca de cada osso, para fora do centro do corpo */
#define SPARKS(o, pos, v, d, dir, out) \
    { \
        s32 n = 0; \
        s32 i; \
        if (VC(void *, VC(void *, o, 0x138), 0x10)) \
            n = FUN_00180d48(VC(void *, VC(void *, o, 0x138), 0x10)); \
        pos = *POS(o); \
        pos.z += VC(f32, o, 0x38) * 0.5f; \
        for (i = 0; i < n; i++) { \
            void *body, *pose; \
            v3_set(&v, 0.0f, 0.0f, 0.0f); \
            body = VC(void *, VC(void *, o, 0x138), 0x10); \
            pose = VC(void *, VC(void *, VC(void *, o, 0x120), 0x40), 0x58); \
            d = *POS(o); \
            FUN_00180f88(body, pose, &d, VC(s32, o, 0x18), i, &v, &out, 0, 1.0f); \
            v3_sub(&dir, &v, &pos); \
            v3_mul(&dir, rsqrt_(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z)); \
            d = dir; \
            FUN_0018b7e0(D_006C3E00, &v, &d, 0.0f); \
        } \
    }

static inline u32 pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 with_alpha(u32 c, u32 a) { return pack(c, c >> 8, c >> 16, a); }

void Power_EffectShapeShift_destroy(Shift *self, s32 flags)
{
    V3 pos, v, d, dir1, dir2;
    s32 out1, out2;
    u32 col;
    u32 k;
    void *res;

    self->vt = D_003B8830;
    if (!self->f3FC) {
        Item *it = find_item(self->owner);

        if (it) it->f34 = 1.0f;
    }
    FUN_001be448(&D_006C1DF8[self->owner->f368]);
    VC1(void, VC(void *, self->owner, 0x150), 0x70, f32, 1.0f);
    self->owner->f3F4 = self->f3F4;
    col = VC(u32, VC(void *, self->owner, 0x138), 0x50);
    res = lump_get_entry(FUN_001c0498(1), D_003D9990, 1);
    if (!self->f3FC) {
        FUN_001a43f8(res, self->owner, 1.0f);
        SPARKS(self->owner, pos, v, d, dir1, out1);
        if (!self->f3FC)
            VC1(void, VC(void *, self->owner, 0x138), 0x18, s32, self->f3A0);
    }
    VC1(void, self->owner, 0x40, f32, self->f394);
    VC1(void, self->owner, 0x30, f32, self->f390);
    for (k = 0; k < 107; k++) {
        self->owner->anim[k].a = self->anim[k].a;
        self->owner->anim[k].b = self->anim[k].b;
    }
    VC1(void, VC(void *, self->owner, 0x138), 0x28, s32, self->f39C);
    if (!self->f3FC)
        FUN_001c31a8(self->owner->f368);
    self->f398 = 0;
    if (!self->f3FC)
        VC1(void, VC(void *, self->owner, 0x138), 0x58, u32, with_alpha(col, 0xFF));
    FUN_001d2bd0(self->owner->f6F8, 0);
    if (self->owner->f49C)
        self->owner->f6C = 0;
    actor_get_flags(self->owner);
    if (!self->f3FC)
        SPARKS(self->owner, pos, v, d, dir2, out2);
    self->f398 = 1;
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
