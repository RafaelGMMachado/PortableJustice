/* FUN_001dc9d8: estado do personagem que vai ate um objeto "swingable" e o agarra (0 = chega, 1 = pega,
 * 2/3 = termina). Irma da FUN_001da500. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Sub { char p0[0xC]; char *vt; };
struct Ent;
struct H { char p0[0xC]; struct Ent *w; };
struct Res { void *f0; char p4[0x130]; void *f134; char p138[4]; void *f13C; char p140[4]; void *f144; };
struct Slot { char p0[0x1C]; u16 flags; char p1E[2]; };
struct Pool { char p0[4]; s8 n; char p5; u16 flags; struct Slot slot[8]; };

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    struct Pool pool;       /* 0x0A8 */
    char p1B0[0xB0];
    struct Res *res;        /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x9A];
    s8 f406;                /* 0x406 */
    char p407[0x325];
    struct Sub *sub[22];    /* 0x72C */
    s32 f784;               /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
    char p790[0x9C];
    s32 f82C;               /* 0x82C */
};

struct Self {
    struct Ent *obj;        /* 0x00 */
    char p4[0xC];
    s8 state;               /* 0x10 */
    char p11[3];
    struct H *h14;          /* 0x14 */
    V3 v18;                 /* 0x18 */
    s32 f24;                /* 0x24 */
    s32 f28;                /* 0x28 */
};
struct Tab { s32 w; char p4[0xB4]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, s32);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFVV)(void *, void *, void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define SETPOS(o, p) VCALL1(PFV, o, 0x10, p)
#define YAW(o) vint(o, 0x18)
#define SETYAW(o, v) VCALL1(PFVI, o, 0x20, v)

extern f32 sqrtf(f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_001354e8(void *, s32);
extern s32 FUN_0013e030(void *);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_0015ead0(s32, f32);
extern s32 FUN_00167d10(void);
extern void FUN_00174bc8(void *, void *, void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern s32 FUN_001c5478(void *, s32, void *, void *);
extern s32 FUN_001c8be8(void *, f32);
extern void FUN_001ca4e8(void *, s32);
extern void FUN_001ca6b8(void *);
extern struct Ent *FUN_001dd478(struct Self *, V3 *, s32, V3 *, V3 *);
extern void FUN_002c14f0(void *);
extern void *lib_memset(void *, s32, s32);
extern void lib_sprintf(void *, void *, s32);

extern u32 D_003F7278;
extern struct Tab D_006C2D60[];
extern char D_003D86D0[];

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
/* o original copia o valor e aplica abs.s no proprio registrador */
static inline f32 fabs_reg(f32 x)
{
#ifdef __mips__
    __asm__("abs.s %0,%0" : "=f"(x) : "0"(x));
    return x;
#else
    return __builtin_fabsf(x);
#endif
}
static inline f32 v3dist(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}
static inline s32 setstate(struct Ent *o, s32 n)
{
    struct Sub *t = o->sub[o->f784];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n))
        return 0;
    o->f78C = n;
    return 1;
}
/* liga bits no componente 0x138 do objeto */
#define ORFLAGS(o1, o2, k) { \
    char *c_ = vget(o1, 0x138); \
    struct VE *e_ = VENT(c_, 0x48); \
    char *self_ = c_ + e_->d; \
    ((PFVI)e_->f)(self_, vint(vget(o2, 0x138), 0x40) | (k)); \
}

static inline u32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 is578(s32 w)
{
    s32 r = 0;

    if (w == 5 || w == 7 || w == 8)
        r = 1;
    return r;
}
/* os ramos dividem a mesma regiao da pilha (CODEGEN_MAP C34) */
union Locals {
    struct { V3 v; f32 pad; } s[8];
    char buf[0x20];
};
#define S(off) (l.s[(off) >> 4].v)

/* desliga o bit 2 da vaga atual; indexado pelo objeto (CODEGEN_MAP C275) */
#define CLEARSLOT(self) { \
    char *o_ = (char *)(self)->obj + ((self)->obj->pool.n - 1) * sizeof(struct Slot); \
    ((struct Ent *)o_)->pool.slot[0].flags &= 0xFFFB; }

void PlayerStateLiftSwingable_v3(struct Self *self, void *in)
{
    union Locals l;

    switch (self->state) {
    case 0: {
        struct Ent *t;
        s16 ang;
        f32 az;

        v3set(&S(0x00), 0.0f, 0.0f, 0.0f);
        v3set(&S(0x10), 0.0f, 0.0f, 0.0f);
        S(0x20) = *POS(self->obj);
        t = FUN_001dd478(self, &S(0x20), YAW(self->obj), &S(0x00), &S(0x10));
        if (t && !vint(vget(t, 0x130), 0x50)) {
            v3set(&S(0x20), 0.0f, 0.0f, 0.0f);
            {
                f32 x = -S(0x10).x * vflt(self->obj, 0x28);
                f32 y = -S(0x10).y * vflt(self->obj, 0x28);

                v3set(&S(0x40), x, y, 0.0f);
            }
            v3sub(&S(0x30), &S(0x00), &S(0x40));
            S(0x20) = S(0x30);
            ang = FUN_00142d70(-S(0x10).y, -S(0x10).x);
            S(0x30) = *POS(self->obj);
            v3sub(&S(0x60), &S(0x20), &S(0x30));
            v3scale(&S(0x50), &S(0x60), 60.0f);
            FUN_00186828(self->obj, &S(0x50), 0, 0, 0, 0);
            S(0x50) = *POS(self->obj);
            v3sub(&S(0x70), &S(0x50), &S(0x20));
            az = fabs_reg(S(0x70).z);
            if (S(0x70).x * S(0x70).x + S(0x70).y * S(0x70).y > 1.0f || az > 6.0f) {
                SETPOS(self->obj, &S(0x30));
            } else {
                SETYAW(self->obj, ang);
                FUN_00174bc8(&self->h14, (char *)t + 0x20, t);
                self->v18 = *POS(t);
                FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f134, 0x806);
                {
                    struct Ent *o = self->obj;
                    s32 w = D_006C2D60[o->f368].w;

                    if (w == 9) {
                        ORFLAGS(o, self->obj, 2)
                    } else if (w == 11 || w == 12) {
                        ORFLAGS(o, self->obj, 1)
                    } else if (w == 3 && FUN_00167d10() == 11) {
                        ORFLAGS(self->obj, self->obj, 1)
                    }
                }
                self->state = 1;
                return;
            }
        }
        setstate(self->obj, self->obj->f788);
        break;
    }
    case 1:
        FUN_001c8be8(self->obj, 2.0f);
        FUN_001c5478(self->obj, 5, in, 0);
        if (self->obj->pool.flags & 0x400) {
            struct Ent *t;

            if (self->h14) {
                t = self->h14->w;
                if (v3dist(&self->v18, POS(t)) < 5.0f
                    && (vint(vget(t, 0x130), 0x20) & 1)
                    && !vint(vget(t, 0x130), 0x50)
                    && !vint(vget(t, 0x128), 0x38)) {
                    s32 w;

                    FUN_002c14f0(t);
                    {
                        char *c = vget(self->obj, 0x128);
                        struct VE *e = VENT(c, 0x20);

                        ((PFVV)e->f)(c + e->d, self->obj, t);
                    }
                    FUN_001ca4e8(self->obj, 4);
                    self->f28 = vint(t, 0x48);
                    w = D_006C2D60[self->obj->f368].w;
                    if (is578(w)) {
                        FUN_001354e8(self->obj, self->f28);
                    } else if (w == 6) {
                        FUN_0013e030(self->obj);
                    }
                    lib_memset(l.buf, 0, 0x20);
                    lib_sprintf(l.buf, D_003D86D0, irand() % 3 + 1);
                    if (l.buf[0]) {
                        void *snd = lump_get_entry(self->obj->res->f0, l.buf, 1);

                        if (snd) {
                            S(0x20) = *POS(self->obj);
                            FUN_001a4640(snd, &S(0x20), 1.0f);
                        }
                    }
                    FUN_0015ead0(0, ((f32)self->f28 + 1.0f) * 3.0f);
                } else {
                    setstate(self->obj, 0);
                    break;
                }
            } else {
                setstate(self->obj, 0);
                break;
            }
            CLEARSLOT(self)
            if (self->f28 == 2) {
                FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f13C, 0x803);
                self->state = 2;
            } else {
                FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f144, 0x806);
                self->state = 3;
            }
        }
        break;
    case 2: {
        s32 r = FUN_001c8be8(self->obj, 1.0f);

        FUN_001c5478(self->obj, 5, in, 0);
        if (r & 0x10) {
            FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f144, 0x806);
            self->state = 3;
        }
        break;
    }
    case 3: {
        f32 k = 1.5f;

        if (self->f28 == 2)
            k = 0.99f;
        FUN_001c8be8(self->obj, k);
        FUN_001c5478(self->obj, 5, in, 0);
        if (self->obj->pool.flags & 0x400) {
            CLEARSLOT(self)
            FUN_001ca6b8(self->obj);
            setstate(self->obj, 0);
            self->obj->f82C = self->f28;
            self->obj->f406 = 0;
        }
        break;
    }
    }
}
