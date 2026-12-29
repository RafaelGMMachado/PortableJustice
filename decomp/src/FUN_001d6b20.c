/* FUN_001d6b20: atualiza por quadro o salto de um heroi: controle no ar, ataques aereos (dois botoes), segundo
 * impulso, freio do salto especial e a escolha do estado ao cair. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Sub { char p0[0xC]; char *vt; } Sub;

typedef struct Obj {
    char *vt;
    char p4[0xC];
    u8 blend;               /* 0x010 */
    char p11[0x5B];
    s32 f6C;                /* 0x06C */
    char p70[0x2F8];
    s32 idx;                /* 0x368 */
    char p36C[0x9B];
    u8 f407;                /* 0x407: bit 0 = no chao */
    char p408[0x228];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Sub *sub[22];           /* 0x72C */
    s32 cur;                /* 0x784 */
    char p788[4];
    s32 state;              /* 0x78C */
} Obj;

typedef struct Jump {
    Obj *obj;
    s32 start;              /* 0x04 */
    s32 end;                /* 0x08 */
    s32 fC;
    s32 phase;              /* 0x10 */
    s32 f14;
    s32 attack;             /* 0x18 */
    s32 f1C;
    s32 until;              /* 0x20 */
    char p24[8];
    s32 busy;               /* 0x2C */
} Jump;

typedef struct In { char p0[0xC]; s32 fC; s32 btn; s32 f14; f32 x; f32 y; } In;
typedef struct Hero { s32 id; char p4[0xB4]; } Hero;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFVF)(void *, f32);
typedef void (*PFV1)(void *, void *);
typedef void (*PFV2)(void *, void *, void *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define BODY(o) VCALL(PFP, o, 0x118)
#define SKEL(o) VCALL(PFP, o, 0x138)

#ifdef __mips__
extern void FUN_00122e68(void *, s32, s32, s32, s32, f32, s32, s32, s32, f32, f32, s32);
#else
extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#endif
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern s32 FUN_001c5478(Obj *, s32, In *, V3 *);
extern s32 FUN_001ca4f0(void *);
extern void FUN_001d75f0(Jump *);
extern void FUN_001d79c8(Jump *, s32);
extern void FUN_001d7c78(Jump *);

extern s32 D_003F7368;
extern s32 D_003F736C;
extern f32 D_003F737C;
extern s8 D_003F758D;
extern s32 D_003FACE0[2];
extern s32 D_003FACE8[2];
extern s32 D_003FACF0[2];
extern Hero D_006C2D60[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline s32 ne(s32 a, s32 k) { return a != k; }

static inline s32 setstate(Obj *o, s32 n) {
    Sub *t = o->sub[o->cur];
    VEnt *e = (VEnt *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n)) return 0;
    o->state = n;
    return 1;
}

static inline s32 can(Jump *s) {
    s32 r = 0;
    s32 yes = 1;
    if (!s->busy && !s->phase && D_003F736C - s->start >= 7 && ne(FUN_001ca4f0(s->obj), 1) && ne(FUN_001ca4f0(s->obj), 4)) r = yes;
    return r;
}

void PlayerStateJumping_v3(Jump *s, In *in)
{
    V3 a, b, c, d;
    s32 id = D_006C2D60[s->obj->idx].id;
    s32 phase;

    if (s->busy) {
        FUN_001d7c78(s);
        if (D_003F736C >= s->until) {
            VCALL1(PFVF, BODY(s->obj), 0x50, -D_003F737C / 60.0f);
            {
                char *o = BODY(s->obj);
                VEnt *e = VENT(o, 0x30);

                o += e->d;
                VRET(PFR, &b, BODY(s->obj), 0x28);
                v3set(&c, 0.0f, 0.0f, D_003F737C * -3.0f * 0.016666668f * 0.999995f);
                a.x = b.x + c.x; a.y = b.y + c.y; a.z = b.z + c.z;
                ((PFV2)e->f)(o, s->obj, &a);
            }
        }
    } else {
        FUN_001c5478(s->obj, (FUN_001ca4f0(s->obj) == 1 || FUN_001ca4f0(s->obj) == 4) ? 6 : 0, in, 0);
    }

    if (D_006C2D60[s->obj->idx].id != 2 && (s->obj->f407 & 1) && !s->phase && D_003F758D) {
        a = *POS(s->obj);
        if (FUN_001b6210(D_003F7368, &a, 8, VCALL(PFF, s->obj, 0x28)) > 0.1f)
            FUN_001d75f0(s);
    }

    if (can(s)) {
        if (in->btn & D_003FACE0[s->obj->idx]) {
            s->attack = 1;
            s->busy = 1;
            FUN_001d79c8(s, 75);
        } else if (in->btn & D_003FACE8[s->obj->idx]) {
            s->attack = 2;
            s->busy = 1;
            FUN_001d79c8(s, 76);
            if (id == 4) {
#ifdef __mips__
                FUN_00122e68(s->obj, 20, 4, 6, 2500, 0.25f, 64, 15, 15, 10.0f, 10.0f, 50);
#else
                FUN_00122e68(s->obj, 20, 4, 6, 2500, 64, 15, 15, 0.25f, 10.0f, 10.0f, 50);
#endif
#ifdef __mips__
                FUN_00122e68(s->obj, 20, 5, 7, 2500, 0.25f, 64, 15, 15, 10.0f, 10.0f, 50);
#else
                FUN_00122e68(s->obj, 20, 5, 7, 2500, 64, 15, 15, 0.25f, 10.0f, 10.0f, 50);
#endif
#ifdef __mips__
                FUN_00122e68(s->obj, 20, 3, 2, 200, 0.25f, 102, 102, 0, 10.0f, 10.0f, 50);
#else
                FUN_00122e68(s->obj, 20, 3, 2, 200, 102, 102, 0, 0.25f, 10.0f, 10.0f, 50);
#endif
            }
        }
    }

    if (!s->busy || D_003F736C >= s->until) {
        {
            char *o = BODY(s->obj);
            VEnt *e = VENT(o, 0x30);

            o += e->d;
            VRET(PFR, &b, BODY(s->obj), 0x28);
            v3set(&d, 0.0f, 0.0f, D_003F737C * 0.016666668f * 0.999995f);
            a.x = b.x - d.x; a.y = b.y - d.y; a.z = b.z - d.z;
            ((PFV2)e->f)(o, s->obj, &a);
            }
    }

    phase = s->phase;
    if (phase == 0) {
        if (D_003F736C == s->start) {
            V3 *v = &a;

            v3set(v, 0.0f, 0.0f, 382.0f);
            if (D_006C2D60[s->obj->idx].id == 4)
                a.z += 75.0f;
            VCALL2(PFV2, BODY(s->obj), 0x30, s->obj, v);
            {
                VEnt *e = VENT(s->obj, 0x10);
                char *o = (char *)s->obj + e->d;
                V3 *p;

                p = POS(s->obj);
                v3set(&c, 0.0f, 0.0f, 0.02f);
                v3add(&b, p, &c);
                ((PFV1)e->f)(o, &b);
            }
        }
        if (((s->obj->f407 ^ 1) & 1) && !s->busy && (FUN_001ca4f0(s->obj) == 1 || FUN_001ca4f0(s->obj) == 4))
            s->phase = 0;
        else if (!s->busy && D_003F736C - s->start >= 2 && (in->btn & D_003FACF0[s->obj->idx]))
            s->phase = 1;
    } else if (phase == 2) {
        if (D_003F736C - s->start < 13) {
            {
                char *o = BODY(s->obj);
                VEnt *e = VENT(o, 0x30);

                o += e->d;
                VRET(PFR, &b, BODY(s->obj), 0x28);
                v3set(&c, 0.0f, 0.0f, 36.0f);
                a.x = b.x + c.x; a.y = b.y + c.y; a.z = b.z + c.z;
                ((PFV2)e->f)(o, s->obj, &a);
            }
        }
        if (id == 2 && !s->busy && D_003F736C == s->end - 5) {
            s->obj->f6C = 1;
            if ((VCALL(PFI, SKEL(s->obj), 0x40) ^ 1) & 1)
                s->obj->blend <<= 1;
            VCALL1(PFII, SKEL(s->obj), 0x48, 1);
        }
    }

    {
        char *o = BODY(s->obj);
        VEnt *e = VENT(o, 0x28);

        ((PFR)e->f)(&a, o + e->d);
    }
    if (a.z < 0.0f) {
        if (s->phase == 1) {
            FUN_001d75f0(s);
        } else if (s->phase == 2) {
            if (((s->obj->f407 ^ 1) & 1)) {
                if (D_003F736C < s->end)
                    return;
                s->attack = 0;
                s->obj->f630 = 0;
                if (id == 4) {
                    s->busy = 0;
                    setstate(s->obj, 10);
                } else if (id == 9 || id == 10 || id == 12 || id == 14) {
                    s->busy = 0;
                    setstate(s->obj, 10);
                } else if (s->busy) {
                    s->busy = 0;
                    setstate(s->obj, 10);
                } else {
                    setstate(s->obj, 8);
                }
            } else {
                s->busy = 0;
                s->phase = 0;
                setstate(s->obj, 8);
            }
        } else if (s->busy) {
            if (D_003F736C < s->until - 2)
                return;
            s->busy = 0;
            if (id == 4)
                s->obj->f630 = 15;
            setstate(s->obj, 10);
        } else {
            setstate(s->obj, 10);
            s->obj->f630 = 8;
        }
    }
}
