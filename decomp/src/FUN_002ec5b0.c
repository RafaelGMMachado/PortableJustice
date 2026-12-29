/* FUN_002ec5b0: agarrão do chefe com o objeto da garra: prende a vítima, deixa que ela gire pelo controle,
 * leva a garra junto e a solta quando a garra perde a vida ou passa do tempo. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003FBCE0, 4");
asm(".extern D_003F9BC0, 4");
asm(".extern D_003F9BC4, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Handle { void *p; } Handle;

typedef struct Anim {       /* em Claw+0x13C */
    char p00[0x20];
    f32 t;                  /* 0x20 */
} Anim;

typedef struct Claw {
    char *vt;               /* 0x000 */
    char p004[0x114];
    Handle target;          /* 0x118 */
    char p11C[0x20];
    Anim anim;              /* 0x13C */
    s32 p160;
    f32 rate;               /* 0x164 */
    s32 f168;               /* 0x168 */
    s32 p16C;
    s32 f170;               /* 0x170 */
} Claw;

typedef struct Victim {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x362];
    s32 pad;                /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC];
    s32 f3EC, f3F0;         /* 0x3EC */
} Victim;

typedef struct Boss {
    char *vt;               /* 0x000 */
    char p004[0x488];
    s32 state;              /* 0x48C */
    char p490[0x64];
    Claw *claw;             /* 0x4F4 */
    char p4F8[0xC];
    s32 f504;               /* 0x504 */
    s32 p508;
    s32 t;                  /* 0x50C */
    s32 p510;
    s32 f514;               /* 0x514 */
    Victim *victim;         /* 0x518 */
} Boss;

typedef struct Orb {
    char p000[0x134];
    s32 flags;              /* 0x134 */
    char p138[0x4C];
    s32 f184;               /* 0x184 */
} Orb;

typedef struct Stick { char p00[0x18]; f32 x, y; } Stick;
typedef struct Hero { char p00[0x6C]; void *o; void *mv; char p74[0x44]; } Hero;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVP)(void *, void *);
typedef void (*PFVI)(void *, s16);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define YAW(o) VCALL(PFI, o, 0x18)
#define SETPOS(o, p) VCALLF(PFVP, o, 0x10, p)
#define MODEL(o) VCALL(PFP, VCALL(PFP, o, 0x138), 0x10)
#define ANIM(o) VCALL(PFP, VCALL(PFP, VCALL(PFP, o, 0x120), 0x40), 0x58)

extern V3 D_006CC770;
extern struct { s32 v; } D_003FBCE0;
extern char D_003E8900[], D_003E8858[], D_003E8790[];
extern struct { char *s; } D_003F9BC0, D_003F9BC4;
extern void *D_003FABF8;
extern Hero D_006C2D60[];

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_002cae10(void *, char *);
extern void FUN_002a40e0(void *, char *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a43f8(void *, void *, f32);
extern u32 FUN_00188c60(void *);
extern void *FUN_0017b380(s32);
extern Orb *LooseIceChunk_construct(void *, V3 *, s32);
extern void FUN_0029e7b0(void *, s32);
extern void FUN_0029d108(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void handle_set(Handle *, void *);
extern void FUN_002f1528(void *, s32);
extern void FUN_002ca790(void *, s32, s32);
extern f32 FUN_002ca018(void *, s32);
extern s32 FUN_002cb4b0(void *);
extern void FUN_002f1c90(void *, s32);
extern Stick *player_pad_input(s32);
extern s32 FUN_0010a5e8(void *);
extern s16 FUN_001440e0(s32, s32, f32, f32, f32);
extern s32 FUN_001ccca8(s32);
extern f32 FUN_002a4608(void *);
extern void FUN_002a45b8(void *, f32);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, BYREF(V3), s32, s32, V3 *, f32 *, void *, f32);
extern void FUN_0011ba58(void *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 dist2d(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    return sqrtf(x * x + y * y);
}

/* direção do ângulo */
#define DIR(out, ang) { \
    f32 x_ = FUN_00142c98(ang); \
    f32 y_ = FUN_00142d50(ang); \
    v3_set(out, x_, y_, 0.0f); }

void FUN_002ec5b0(Boss *self)
{
    V3 a, b, c, d;
    s32 i, h, j;

    if (self->state == 11)
        return;
    if (!self->f504 || !self->victim) {
        if (self->claw) {
            Anim *n = &self->claw->anim;

            if (n->t > 0.0f) {
                self->claw->rate = -1.0f;
            } else {
                n->t = 0.0f;
                self->claw->f170 = 1;
                self->claw->f168 = 0;
            }
        }
        return;
    }
    self->f514 = 0;
    self->t++;
    if (!D_003FBCE0.v) {
        v3_zero(&D_006CC770);
        D_003FBCE0.v = 1;
    }
    if (self->t == 1) {
        FUN_002cae10(self, D_003E8900);
        D_006CC770 = *POS(self->victim);
        FUN_002a40e0(self->claw, D_003E8858, 0x1004);
        self->claw->f168 = 1;
        self->claw->rate = 1.0f;
        self->claw->f170 = 0;
        SETPOS(self->claw, &D_006CC770);
        FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BC0.s, 1), self, 1.0f);
        for (i = 14; i >= 0; i--) {
            u16 ang = FUN_00188c60(self) % 0xFFFE;
            s32 n;
            Orb *o;

            DIR(&a, ang)
            v3_mul(&c, &a, 36.0f);
            v3_sum(&b, &D_006CC770, &c);
            n = FUN_00188c60(self) % 5 + 5;
            o = LooseIceChunk_construct(FUN_0017b380(0x248), &b, n);
            FUN_0029e7b0(o, 0x20050);
            FUN_0029d108(o, 0x78);
            o->flags |= 0x400;
            o->f184 = 1;
        }
    }
    if (self->t == 20)
        self->claw->f170 = 1;
    if (self->t == 45) {
        f32 dist = dist2d(POS(self->victim), POS(self->claw));
        f32 dz;
        {
            V3 *p = POS(self->victim);
            V3 *q = POS(self);

            dz = p->z - q->z;
        }

        if (dist < 20.0f && !self->victim->f3DC && dz < 1.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 24));
            FUN_00188fd0(self->claw, actor_get_flags(self->claw) & ~(s64)0x200);
            handle_set(&self->claw->target, self->victim);
            self->claw->f170 = 0;
            SETPOS(self->victim, &D_006CC770);
            self->victim->f3F0 = 1;
            self->victim->f3EC = 1;
            FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BC4.s, 1), self, 1.0f);
        } else {
            FUN_002f1528(self, 0);
            self->victim = 0;
            self->f504 = 0;
            self->claw->f170 = 0;
            FUN_00188fd0(self->claw, actor_get_flags(self->claw) | 0x200);
        }
    } else if (({ s32 lim = 105; self->t > lim; })) {
        Stick *st;

        FUN_002ca790(self, 3, 0);
        if (FUN_002ca018(self, 3) < 72.0f && FUN_002cb4b0(self))
            FUN_002f1c90(self, 900);
        st = player_pad_input(self->victim->pad);
        if (__builtin_fabsf(st->x * st->y) > 0.001f) {
            s16 ang = FUN_00142d70(st->x, st->y);

            { s32 k = FUN_0010a5e8(D_003FABF8) + 0x41C2; ang -= k; }
            ang = FUN_001440e0(YAW(self->victim), ang, 1.0f, -1.0f, -1.0f);
            VCALLF(PFVI, self->victim, 0x20, ang);
        }
        for (h = 0; h < 2; h++) {
            if (FUN_001ccca8(h))
                VCALLF(PFVP, D_006C2D60[h].mv, 0x70, self->claw);
        }
        a = *POS(self->victim);
        {
            Victim *v = self->victim;

            DIR(&d, v->yaw)
        }
        v3_mul(&b, &d, 0.01f);
        v3_add(&a, &b);
        SETPOS(self->claw, &a);
    }
    if (FUN_002a4608(self->claw) <= 0.0f || ({ s32 lim = 1200; self->t > lim; })) {
        s32 n = FUN_00180d48(MODEL(self->claw));

        for (j = 19; j >= 0; j--) {
            s32 idx = (s32)FUN_00188c60(self) % n;
            void *m, *k;
            s32 yaw;

            v3_zero(&a);
            m = MODEL(self->claw);
            k = ANIM(self->claw);
            b = *POS(self->claw);
            yaw = YAW(self->claw);
            FUN_00180f88(m, k, BYREF_ARG(b), yaw, idx, &a, 0, 0, VCALL(PFF, self->claw, 0x78));
        }
        FUN_0011ba58(self->claw, 40);
        FUN_002f1528(self, 1);
        self->victim->f3F0 = 0;
        self->victim->f3EC = 0;
        self->f504 = 0;
        self->claw->f168 = 0;
        self->claw->f170 = 1;
        FUN_00188fd0(self->claw, actor_get_flags(self->claw) | 0x200);
        handle_set(&self->claw->target, 0);
        FUN_002a45b8(self->claw, 500.0f);
        self->victim = 0;
        FUN_00188fd0(self, actor_get_flags(self) & ~((s64)0x8000 << 24));
    }
}
