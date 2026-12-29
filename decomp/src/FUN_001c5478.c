#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

struct VE { s16 d; s16 i; void *f; };
struct Sub { char p0[0xC]; char *vt; };
struct Tab { s32 w; char p[0xB4]; };
struct In { char p0[0x18]; f32 x; f32 y; };

struct Obj {
    char* vt; /* 0x0 */
    s16 ang; /* 0x4 */
    char p6[0x7A];
    V2 v80; /* 0x80 */
    char p88[0x30];
    f32 fB8; /* 0xB8 */
    char pBC[0x4];
    f32 fC0; /* 0xC0 */
    char pC4[0x4];
    s32 fC8; /* 0xC8 */
    char pCC[0xC];
    f32 fD8; /* 0xD8 */
    char pDC[0x4];
    f32 fE0; /* 0xE0 */
    char pE4[0x14];
    f32 fF8; /* 0xF8 */
    char pFC[0x4];
    f32 f100; /* 0x100 */
    char p104[0x4];
    f32 f108; /* 0x108 */
    char p10C[0xC];
    f32 f118; /* 0x118 */
    char p11C[0x4];
    f32 f120; /* 0x120 */
    char p124[0x4];
    f32 f128; /* 0x128 */
    char p12C[0xA4];
    s64 f1D0; /* 0x1D0 */
    char p1D8[0x20];
    s32 f1F8; /* 0x1F8 */
    char p1FC[0x18];
    V2 v214; /* 0x214 */
    char p21C[0x14C];
    s32 f368; /* 0x368 */
    char p36C[0x10];
    f32 f37C; /* 0x37C */
    char p380[0x8];
    u8 b388; /* 0x388 */
    u8 b389; /* 0x389 */
    char p38A[0x16];
    u8 b3A0; /* 0x3A0 */
    char p3A1[0x3B];
    s32 f3DC; /* 0x3DC */
    char p3E0[0x8];
    s32 f3E8; /* 0x3E8 */
    s32 f3EC; /* 0x3EC */
    char p3F0[0xC];
    s32 f3FC; /* 0x3FC */
    char p400[0x4];
    u16 h404; /* 0x404 */
    char p406[0x2];
    V2 v408; /* 0x408 */
    V2 v410; /* 0x410 */
    char p418[0x140];
    s32 f558; /* 0x558 */
    char p55C[0xC];
    s32 f568; /* 0x568 */
    char p56C[0x50];
    s32 f5BC; /* 0x5BC */
    char p5C0[0x1C];
    s32 f5DC; /* 0x5DC */
    char p5E0[0x174];
    struct Sub* f754; /* 0x754 */
    char p758[0x2C];
    s32 f784; /* 0x784 */
    char p788[0x4];
    s32 f78C; /* 0x78C */
    s32 f790; /* 0x790 */
    char p794[0x94];
    f32 f828; /* 0x828 */
    s32 f82C; /* 0x82C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })
#define VRET(T, r, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(r, o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI1)(void *, void *);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFV1)(void *, void *);
typedef void (*PFV2)(void *, void *, void *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define TURN(k) (self->ang = FUN_001440e0(self->ang, ang, k, -1.0f, -1.0f))
#define BIT35 (((s64)0x8000) << 20)

extern f32 sqrtf(f32);
extern s32 FUN_001c8be8(struct Obj *, f32);
extern f32 FUN_001c5390(s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 FUN_00181660(s32);
extern s16 FUN_001440e0(s16, s16, f32, f32, f32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00188c88(struct Obj *);
extern s32 FUN_00163408(f32, f32, struct Obj *, struct Obj *, u32, s32, f32 *, s32 *, V3 *);
extern s32 FUN_001bb550(s32, V3 *, f32, f32);
#ifdef __mips__
extern s32 FUN_001bb488(s32, V3 *, f32, s32 *);
#else
extern s32 FUN_001bb488(s32, V3 *, s32 *, f32);
#endif
extern void lib_sprintf(char *, char *, ...);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, struct Obj *, f32);
extern void *SpellWhirlwind_type(void);
extern void *SpellGeyser_type(void);
extern s32 FUN_001ca3b0(struct Obj *, void *);
extern void FUN_001c5118(struct Obj *, V3 *, s32 *);
extern void *Power_BuffSpeedBurst_type(void);
extern s32 FUN_00186828(struct Obj *, V3 *, s32, s32, s32, s32);
extern s32 player_is_present(s32);
extern s64 actor_get_flags(struct Obj *);
extern void FUN_001d90b8(void *);
extern void FUN_001d95e0(void *);
extern void FUN_001d6578(void *);
extern s32 FUN_001cd490(s32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern void FUN_001cd4b0(s32, s32);
extern s32 FUN_001816a0(s32);

extern s32 D_003F6ED0;
extern s32 D_003F736C;
extern s32 D_003F7368;
extern f32 D_003FB168;
extern struct Rng { s32 seed; } D_003F727C;
extern char D_003D76D0[];
extern char D_003F87D8[];
extern struct Tab D_006C2D60[];
extern V3 D_006C2D50;
extern V3 D_004D5838;
extern s32 D_003FABF4;
extern s8 D_003F7D52;
extern s8 D_003F7D58;
extern s8 D_003F758D;
extern s32 D_003FAA60;
extern s32 D_003FABCC;
extern V3 D_00575180[];

static inline s32 camoff(s32 i, s32 k)
{
    return FUN_00181660(i) + k;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline V3 *v3scaler(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
    return r;
}

static inline void v3addto(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline f32 blend(f32 s)
{
    if (s < 0.43f)
        return s / 0.43f;
    if (s < 0.7f)
        return (s - 0.43f) / 0.26999998f * 0.35000002f + 1.0f;
    return (s - 0.7f) / 0.3f * 0.14999998f + 1.35f;
}

s32 FUN_001c5478(struct Obj *self, s32 mode, struct In *in, V3 *dir)
{
    V3 pos;
    V3 d;
    V3 t20;
    union { V3 v; V2 w; } u30;
#define t30 u30.v
    V3 t40;
    union { char buf[0x40]; V3 v; } u50;
    V3 t90;
    s32 hit2;
    s32 mask;
    s32 ret;
    f32 vmax;
    f32 speed;
    f32 vx, vy;
    f32 f;
    f32 r;
    s16 ang;
    s32 hit;
    V3 *q;
    s32 st4;
    s32 res;
    s32 i;

    if (self->f3FC) {
        if (D_003F6ED0)
            return 0;
        self->f3FC = 0;
    }
    if (self->h404) {
        self->h404--;
        return FUN_001c8be8(self, 1.0f);
    }
    if (self->f3E8)
        return 0;
    ret = 0;
    pos = *POS(self);
    mask = 0;
    v3set(&d, 0, 0, 0);
    if (self->b388) {
        self->b388--;
        in->x = 0;
        in->y = 0;
    }
    vx = 0;
    vmax = FUN_001c5390(self->f368);
    vy = 0;
    speed = vmax * sqrtf(in->x * in->x + in->y * in->y);
    ang = FUN_00142d70(in->x, in->y) - camoff(self->f368, 0x41C2);
    if (vmax < speed)
        speed = vmax;
    if (speed < 0.1f)
        speed = 0;
    if (mode != 5 && 0.01f < speed) {
        if (mode == 1) {
            /* Bracos iguais: so o load e a comparacao mortos sobram, como no original.
               Os dois asm precisam ficar na MESMA linha: o RTL guarda o numero da linha
               e em linhas diferentes os bracos nao se fundem. */
            if (self->f784 == 15) { __asm__("" ::: "memory"); } else { __asm__("" ::: "memory"); }
            TURN(0.2f);
        } else if (mode == 3) {
        } else if (mode == 4)
            TURN(0.051367663f);
        else if (mode == 7)
            TURN(speed * 0.04f);
        else if (mode == 8)
            TURN(speed * 0.04f * 0.25f);
        else if (mode == 9)
            TURN(0.6f);
        else if (mode == 10)
            TURN(0.2f);
        else {
                f32 k;
                s32 st = self->f784;
                if (st == 8 || st == 10 || st == 6 || st == 9)
                    TURN(speed * 0.142f);
                else {
                    k = 0.4f;
                    if (!self->f3DC) {
                        if (self->f790 == 1) {
                            if (self->f82C == 2)
                                k = 0.05f;
                            else if (self->f82C == 1)
                                k = 0.26f;
                        } else if (self->f790 == 4) {
                            if (self->f82C == 2)
                                k = 0.13f;
                            else if (self->f82C == 1)
                                k = 0.3f;
                        }
                    }
                    TURN(k);
                }
        }
        vx = FUN_00142d50(self->ang + camoff(self->f368, 0x4000)) * speed;
        vy = FUN_00142c98(self->ang + camoff(self->f368, 0x4000)) * speed;
    }
    if (mode == 2 || self->f784 == 1)
        speed = 1.0f;
    if (self->f1D0 & BIT35) {
        hit = 1;
        if (D_003FB168 != 0.0f && !(D_003F736C & 0xF))
            FUN_00163408(D_003FB168, D_003FB168 * FUN_00188c88(self) * 1.2f, self, self, 0x800018, 0, 0, 0, 0);
        if (speed < 0.01f) {
            if (!(D_003F736C & 0xF)) {
                V3 *p = POS(self);
                v3set(&t30, 0, 0, 12.0f);
                v3sub(&t20, p, &t30);
                hit = FUN_001bb550(D_003F7368, &t20, 300.0f, 12.0f);
            }
        } else {
            V3 *p = POS(self);
            v3set(&t40, 0, 0, 12.0f);
            v3sub(&t20, p, &t40);
            hit = FUN_001bb550(D_003F7368, &t20, 300.0f, 12.0f);
        }
        if (!hit)
            self->f1D0 &= ~BIT35;
    } else if (!(D_003F736C & 3)) {
        f32 h = 12.0f;
        t20 = *POS(self);
#ifdef __mips__
        if (FUN_001bb488(D_003F7368, &t20, h, &hit2)) {
#else
        if (FUN_001bb488(D_003F7368, &t20, &hit2, h)) {
#endif
            self->f1D0 |= BIT35;
            D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
            lib_sprintf(u50.buf, D_003D76D0, 1);
            FUN_001a43f8(lump_get_entry(D_003F87D8, u50.buf, 1), self, 0.4f);
            {
                V3 *p = POS(self);
                v3set(&t90, 0, 0, 12.0f);
                v3sub(&t30, p, &t90);
            }
            FUN_001bb550(D_003F7368, &t30, 1000.0f, 24.0f);
        }
    }
    if (mode == 0) {
        f32 a, b, t;
        f = blend(speed);
        if (0.01f < f) {
            if (self->f3DC)
                self->f37C += 0.05f;
            else
                self->f37C += 0.1f;
            if (1.0f < self->f37C) {
                self->f37C = 1.0f;
                self->fC8 = 0;
            }
        } else {
            if (self->f3DC)
                self->f37C -= 0.05f;
            else
                self->f37C -= 0.1f;
            if (self->f37C < 0.0f)
                self->f37C = 0.0f;
        }
        speed = self->f828 + (speed - self->f828) * 0.1f;
        if (self->f784 == 8 || (self->f784 == 6 && self->f5BC == 2))
            ret = FUN_001c8be8(self, 1.0f);
        else if (self->f784 == 9)
            ret = FUN_001c8be8(self, 1.0f);
        else if (self->f784 == 6 || (f < 0.01f && self->f37C < 0.05f))
            ret = FUN_001c8be8(self, 1.0f);
        else {
            if (D_006C2D60[self->f368].w == 4 && FUN_001ca3b0(self, SpellWhirlwind_type()))
                f = 1.0f;
            if (D_006C2D60[self->f368].w == 10 && FUN_001ca3b0(self, SpellGeyser_type()))
                f = 1.0f;
            ret = FUN_001c8be8(self, f);
        }
        if (self->f828 - speed < -0.05f)
            speed = self->f828 + 0.05f;
        t = 1.0f - (vmax - speed) / vmax;
        if (self->f3DC) {
            self->fB8 = 1.0f;
            self->f118 = self->f120 = 0.0f;
            self->fC0 = 1.0f;
            self->fE0 = self->fD8 = self->f37C * (t + 0.01f) * 3.5f;
            self->f100 = self->fF8 = self->f37C * (t - 0.7f) * 3.5f;
        } else {
            self->fB8 = 1.0f;
            self->f118 = self->f120 = 0.0f;
            self->fC0 = 1.0f;
            self->fE0 = self->fD8 = self->f37C * (t + 0.01f) * 3.5f;
            self->f100 = self->fF8 = self->f37C * (t - 0.7f) * 3.5f;
        }
        self->f828 = speed;
        self->f108 = self->f128;
        {
            s32 c = -FUN_00181660(self->f368);
            s32 c1 = c - 0x4000;
            s32 c2;
            v3set(&t20, 0, 0, 0);
            v3set(&t30, -FUN_00142c98(c1), -FUN_00142d50(c1), 0);
            c2 = c - 0x8000;
            v3set(&t40, -FUN_00142c98(c2), -FUN_00142d50(c2), 0);
            v3scale(&d, &t30, vy * -180.0f);
            v3addto(&d, v3scaler(&t20, &t40, vx * 180.0f));
        }
        if ((self->f784 >= 8 && self->f784 <= 10) || self->f784 == 6) {
            f32 w = 0.07f;
            if (speed < 0.2f)
                w = 0.07f * 0.3f;
            d.x = w * d.x + (1.0f - w) * self->v408.x;
            d.y = w * d.y + (1.0f - w) * self->v408.y;
        }
        self->v410.x = d.x;
        self->v410.y = d.y;
    } else if (mode == 6) {
        f32 k;
        f = blend(speed);
        if (0.01f < f) {
            if (self->f3DC)
                self->f37C += 0.05f;
            else
                self->f37C += 0.1f;
            if (1.0f < self->f37C) {
                self->f37C = 1.0f;
                self->fC8 = 0;
            }
        } else {
            if (self->f3DC)
                self->f37C -= 0.05f;
            else
                self->f37C -= 0.1f;
            if (self->f37C < 0.0f)
                self->f37C = 0.0f;
        }
        if (f < 0.01f && self->f37C < 0.05f)
            ret = FUN_001c8be8(self, 1.0f);
        else
            ret = FUN_001c8be8(self, f);
        if (self->f828 - speed < -0.05f)
            speed = self->f828 + 0.05f;
        k = 3.0f;
        if (self->f790 == 4) {
            f32 t = 1.0f - (vmax - speed) / vmax;
            self->fB8 = 1.0f;
            self->f118 = self->f120 = 0.0f;
            self->fC0 = 1.0f;
            self->fE0 = self->fD8 = self->f37C * t * k;
            self->f100 = self->fF8 = self->f37C * (t - 0.65f) * k;
        } else {
            f32 z = 0.0f;
            self->fC0 = 1.0f;
            self->fE0 = f;
            self->f100 = z;
            self->fF8 = z;
            self->f120 = z;
            self->fD8 = f;
            self->fB8 = 1.0f;
            self->f118 = z;
        }
        self->f828 = speed;
        {
            s32 c = -FUN_00181660(self->f368);
            s32 c1 = c - 0x4000;
            s32 c2;
            v3set(&t20, 0, 0, 0);
            v3set(&t30, -FUN_00142c98(c1), -FUN_00142d50(c1), 0);
            c2 = c - 0x8000;
            v3set(&t40, -FUN_00142c98(c2), -FUN_00142d50(c2), 0);
            v3scale(&d, &t30, vy * -180.0f);
            v3addto(&d, v3scaler(&t20, &t40, vx * 180.0f));
        }
        self->v410.x = d.x;
        self->v410.y = d.y;
    } else if (mode == 1 || mode == 7 || mode == 4 || mode == 9 || mode == 10 || mode == 8) {
        d.x = 0;
        d.y = 0;
        self->f37C = 0;
        self->fE0 = d.x;
        self->fD8 = d.x;
        self->f100 = d.x;
        self->fF8 = d.x;
        self->f120 = d.x;
        self->f118 = d.x;
    } else if (mode == 2) {
        f32 k = 300.0f;
        d.x = FUN_00142c98(self->ang) * k;
        d.y = FUN_00142d50(self->ang) * k;
    } else if (mode == 5) {
        if (dir)
            d = *dir;
        else
            d.x = d.y = 0.0f;
        if (self->f784 == 3 || self->f784 == 7) {
            self->v410.x = 0;
            self->v410.y = 0;
            ret = FUN_001c8be8(self, 1.0f);
        } else if (self->f784 == 4 || self->f784 == 12 || self->f784 == 18)
            FUN_001c8be8(self, 1.0f);
    }
    self->b3A0 = 0;
    if (self->f784 == 1) {
        f32 z = 0;
        f32 t = (f32)(D_003F736C - self->f1F8);
        if (0.103f * 60.0f <= t && t <= 0.391f * 60.0f) {
            d.x = FUN_00142c98(self->ang) * z;
            d.y = FUN_00142d50(self->ang) * z;
        }
    }
    {
        f32 k = VCALL(PFF, VCALL(PFP, self, 0x150), 0x68);
        d.x *= k;
        d.y *= k;
        d.z *= k;
    }
    if (D_003FABF4 >= 2 && !D_003F7D52 && (st4 = self->f784 ^ 4) != 0)
        FUN_001c5118(self, &d, &mask);
    if (D_006C2D60[self->f368].w == 4) {
        void *o = VCALL(PFP, self, 0x150);
        if (VCALL1(PFI1, o, 0x20, Power_BuffSpeedBurst_type()))
            FUN_001c5118(self, &d, &mask);
    }
    {
        f32 k = 60.0f;
        V3 *g = &D_006C2D50;
        v3set(&t20, 0, 0, 0);
        t20.x = POS(self)->x + d.x / k;
        t20.y = POS(self)->y + d.y / k;
        t20.z = POS(self)->z;
        v3set(&t30, d.x + self->v80.x * k, d.y + self->v80.y * k, d.z);
        D_006C2D50 = t30;
        {
            void *o = VCALL(PFP, self, 0x118);
            q = &t40;
            VCALL2(PFV2, o, 0x30, self, ({
                VRET(PFR, q, VCALL(PFP, self, 0x118), 0x28);
                v3set(&u50.v, 0, 0, VCALL(PFF, VCALL(PFP, self, 0x118), 0x48));
                v3set(&t30, t40.x + u50.v.x, t40.y + u50.v.y, t40.z + u50.v.z);
                &t30;
            }));
        }
        if (mode != 5) {
            VRET(PFR, &t30, VCALL(PFP, self, 0x118), 0x28);
            g->z += t30.z;
        } else {
            VRET(PFR, &t30, VCALL(PFP, self, 0x118), 0x28);
            g->z = t30.z;
        }
        VCALL2(PFV2, VCALL(PFP, self, 0x118), 0x30, self, &D_006C2D50);
    }
    if (self->f3EC)
        D_006C2D50 = D_004D5838;
    res = FUN_00186828(self, &D_006C2D50, 0, 0, 0, 0);
    u30.w.x = 0;
    u30.w.y = 0;
    self->v80 = u30.w;
    if (res & 3)
        self->b3A0 = res;
    if ((res & 2) && player_is_present(self->f368) && !(actor_get_flags(self) & 8))
        D_003F7D58 = 1;
    if (res & 3) {
        self->v214.x = self->v214.y = 0.0f;
        if (self->f784 == 4)
            FUN_001d90b8(&self->f568);
        else if (self->f784 == 3)
            FUN_001d95e0(&self->f558);
    } else {
        self->v214 = self->v410;
        self->v214.x *= VCALL(PFF, VCALL(PFP, self, 0x150), 0x68);
        self->v214.y *= VCALL(PFF, VCALL(PFP, self, 0x150), 0x68);
    }
    if (res & 4) {
        self->b389 = 15;
        if (self->f784 == 10) {
            char *o = (char *)self->f754;
            struct VE *e = (struct VE *)(*(char **)(o + 0xC) + 0x28);
            if (((PFII)e->f)(o + e->d, 11))
                self->f78C = 11;
        } else if (self->f784 == 4)
            FUN_001d90b8(&self->f568);
        else if (self->f784 == 3)
            FUN_001d95e0(&self->f558);
        else if (self->f784 == 7)
            FUN_001d6578(&self->f5DC);
    } else {
        self->b389--;
        if ((s8)self->b389 < 0)
            self->b389 = 0;
    }
    if (D_003F758D && self->f3DC && !(D_003FAA60 & 0x400)) {
        if (FUN_001cd490(self->f368) && (t30 = *POS(self), FUN_001b6210(D_003F7368, &t30, 8, 8.0f) != 0.0f))
            FUN_001cd4b0(self->f368, 0);
        else if (!FUN_001cd490(self->f368) && (t40 = *POS(self), FUN_001b6210(D_003F7368, &t40, 8, 8.0f) == 0.0f))
            FUN_001cd4b0(self->f368, 1);
    }
    if (!FUN_001816a0(self->f368) && D_003FABCC >= 2 && !D_003F7D52) {
        if (t20.x != POS(self)->x || t20.y != POS(self)->y) {
            v3set(&t30, 0, 0, 0);
            t30.x = POS(self)->x - pos.x;
            t30.y = POS(self)->y - pos.y;
            t30.z = POS(self)->z - pos.z;
            for (i = 0; i < 4; i++) {
                if ((mask >> i) & 1) {
                    V3 *n = &D_00575180[i];
                    if (t30.x * n->x + t30.y * n->y + t30.z * n->z < 0.0f) {
                        VCALL1(PFV1, self, 0x10, ({
                            v3set(&t40, pos.x, pos.y, POS(self)->z);
                            &t40;
                        }));
                        break;
                    }
                }
            }
        }
    }
    self->v408 = self->v410;
    return ret;
}
