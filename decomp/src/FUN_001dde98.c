/* FUN_001dde98: atualiza por quadro o "segurar e agarrar" de um heroi: conta o tempo parado, le os botoes e
 * escolhe a acao conforme o estado (0, 4, 1, 2, 3, 5). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct H { char p[0xC]; char *w; } H;

/* Vagas da pilha divididas entre os ramos (o nome e o deslocamento). */
typedef union Slot16 { V3 v; V2 w; H *h; f32 pad[4]; } Slot16;

typedef struct Res { char p0[0x14]; f32 time; } Res;
typedef struct Anim { void *f0; Res *res; } Anim;
typedef struct Link { char p0[0x14]; s32 f14; } Link;
typedef struct Play { Res *res; Link *link; f32 f8; f32 fC; f32 f10; f32 f14; f32 f18; s16 mask; s16 f1E; } Play;
typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5[3];
    Play play[8];           /* 0x08 */
} Pool;
typedef struct Sub { char p0[0xC]; char *vt; } Sub;

typedef struct Obj {
    char *vt;
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char p1B0[0xB0];
    Anim *anim;             /* 0x260 */
    char p264[0x104];
    s32 idx;                /* 0x368 */
    char p36C[8];
    s32 f374;               /* 0x374 */
    char p378[0x48];
    s16 idle;               /* 0x3C0 */
    char p3C2[0x126];
    char f4E8[0xEC];        /* 0x4E8 */
    s32 f5D4;               /* 0x5D4 */
    char p5D8[0x154];
    Sub *sub[22];           /* 0x72C */
    s32 cur;                /* 0x784 */
    char p788[4];
    s32 state;              /* 0x78C */
} Obj;

typedef struct Self { Obj *obj; s32 start; s32 end; s32 fC; s32 f10; } Self;
typedef struct In { char p0[0xC]; s32 fC; s32 btn; s32 f14; f32 x; f32 y; } In;
typedef struct Hero { char p0[0xB4]; s32 fB4; } Hero;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VRET(T, r, o, off) ({ V3 *r_ = (r); char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(r_, o_ + e_->d); })

typedef char *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFV)(void *, V3 *);
typedef void (*PFR)(V3 *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define BIT34 (((s64)0x8000) << 19)
#define TARGET FUN_0025a298((H **)VCALL(PFP, VCALL(PFP, s->obj, 0x128), 0x18))
#define RADIUS VCALL(PFF, FUN_0025a298(&s0.h), 0x28)
#define FROZEN (D_003FAA60 & 0x10000000)

extern f32 sqrtf(f32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 anim_advance(void *, f32, V3 *, V2 *, s16 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void list_free_all(H **);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001924c8(V2 *, s32 *, s32 *);
extern s32 FUN_00192620(s32, s32, s32);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);
extern s32 FUN_001c5478(Obj *, s32, In *, V3 *);
extern s32 FUN_001c7a98(s32, s32);
extern void FUN_001c87a0(s32, s32);
extern void FUN_001c8b68(void *);
extern s32 FUN_001c8be8(void *, f32);
extern s32 FUN_001c98d8(void *, In *);
extern void FUN_001ca4e8(void *, s32);
extern s32 FUN_001ca4f0(void *);
extern void FUN_001ca728(void *);
extern void FUN_001caf90(void *, s32);
extern void FUN_001cb380(void *);
extern void FUN_001cba28(void *, f32, f32);
extern s32 FUN_001cca60(void *);
extern s32 FUN_001ccca8(s32);
extern void FUN_001ce040(void *, s32, s32);
extern void FUN_001defb8(Self *);
extern void handle_set(H **, char *);
extern char *handle_target(H **);
extern s32 lib_fixunssfsi(f32);
extern s32 lib_strcasecmp(char *, char *);

extern char D_003D87B0[];
extern u32 D_003F727C;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern s32 D_003FAA60;
extern s32 D_003FACE0[2];
extern s32 D_003FACE8[2];
extern s32 D_003FACF0[2];
extern s32 D_003FACF8[2];
extern s32 D_003FAD00[2];
extern s32 D_003FAD20[2];
extern Hero D_006C2D60[];

static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v2add(V2 *r, V2 *a, V2 *b) { v2set(r, a->x + b->x, a->y + b->y); }
static inline void v2scale(V2 *r, V2 *a, f32 k) { v2set(r, a->x * k, a->y * k); }
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline f32 rsqrt_(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void v2norm(V2 *v, V2 *ret) {
    f32 k = rsqrt_(v->x * v->x + v->y * v->y);
    v->x *= k;
    v->y *= k;
    *ret = *v;
}

static inline s32 any(In *in, s32 mask) {
    if ((in->btn & mask) || (in->fC & mask) || (in->f14 & mask)) return 1;
    return 0;
}

static inline s32 setstate(Obj *o, s32 n) {
    Sub *t = o->sub[o->cur];
    VEnt *e = (VEnt *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n)) return 0;
    o->state = n;
    return 1;
}

static inline u32 rnd16(void) {
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return D_003F727C >> 16;
}

void PlayerStateNormal_v3(Self *s, In *in) {
    Slot16 s0, s10, s20, s30, s40;
    V3 v50, v60, v70, v80;
    s16 turn;
    s32 cx, cy;
    s32 r = 0;
    s32 st;
    f32 len;

    s->obj->idle++;
    len = sqrtf(in->x * in->x + in->y * in->y);
    if ((len > 0.001f || in->btn) && !FUN_001ccca8(s->obj->idx)) s->obj->idle = 0;
    if (s->f10) s->f10 = 0;
    if (s->obj->idle > 3600) {
        if (rnd16() < 0x1999) FUN_001defb8(s);
        FUN_001c87a0(s->obj->idx, 2);
        s->obj->idle = 0;
    }
    st = FUN_001ca4f0(s->obj);
    if (st == 0) {
        if (any(in, D_003FAD20[s->obj->idx])) {
            if (FUN_001c98d8(s->obj, in)) setstate(s->obj, 0x11);
        } else if (in->btn & D_003FACE0[s->obj->idx]) {
            if (!FROZEN) {
                FUN_001ce040(s->obj->f4E8, 1, 1);
                return;
            }
        } else if (in->btn & D_003FACE8[s->obj->idx]) {
            if (!FROZEN) {
                FUN_001ce040(s->obj->f4E8, 2, 1);
                return;
            }
        } else if (s->obj->f374 == 1 || ((in->fC & D_003FAD00[s->obj->idx]) && !FROZEN)) {
            if (FUN_001c7a98(s->obj->idx, s->obj->cur)) {
                s->obj->pool.n = 4;
                setstate(s->obj, 0xF);
            }
        } else if (in->btn & D_003FACF0[s->obj->idx]) {
            s0.v = *POS(s->obj);
            if (FUN_001b6210(D_003F7368, &s0.v, 8, 8.0f) == 0.0f) {
                setstate(s->obj, 6);
                s->obj->f5D4 = 0;
            }
            return;
        } else if (in->btn & D_003FACF8[s->obj->idx]) {
            s32 k = FUN_001cca60(s->obj);

            if (k == 1) {
                setstate(s->obj, 0xD);
                return;
            }
            if (k == 2) {
                setstate(s->obj, 0xE);
                return;
            }
        }
        r = FUN_001c5478(s->obj, 0, in, 0);
    } else if (st == 4) {
        r = FUN_001c5478(s->obj, 6, in, 0);
        if (FUN_001c98d8(s->obj, in)) {
            FUN_001caf90(s->obj, 0);
            setstate(s->obj, 0x11);
        } else {
            if (in->btn & D_003FAD00[s->obj->idx]) {
                FUN_001caf90(s->obj, 0);
            } else if (in->btn & D_003FACF0[s->obj->idx]) {
                s0.v = *POS(s->obj);
                if (FUN_001b6210(D_003F7368, &s0.v, 8, 8.0f) == 0.0f) {
                    setstate(s->obj, 6);
                    s->obj->f5D4 = 0;
                }
            } else if (in->btn & D_003FACF8[s->obj->idx]) {
                FUN_00106938(&s->obj->pool, s->obj->anim[0x2F].res, 0x802, 0.02f, 0.1f);
                FUN_001ca4e8(s->obj, 5);
            } else if ((in->btn & D_003FACE8[s->obj->idx]) || (in->btn & D_003FACE0[s->obj->idx])) {
                if (!FROZEN) {
                    FUN_001ce040(s->obj->f4E8, 6, 1);
                    return;
                }
            }
        }
    } else if (st == 1) {
        s32 held;

        r = FUN_001c5478(s->obj, 6, in, 0);
        {
            H **h = (H **)VCALL(PFP, VCALL(PFP, s->obj, 0x128), 0x18);

            s0.h = 0;
            handle_set(&s0.h, handle_target(h));
        }
        held = s0.h ? (actor_get_flags(TARGET) & BIT34) != 0 : 0;
        if (FUN_001c98d8(s->obj, in)) {
            if (!held) {
                FUN_001ca728(s->obj);
                setstate(s->obj, 0x11);
            }
        } else {
            if (in->btn & D_003FAD00[s->obj->idx]) {
                if (!held) {
                    FUN_001cba28(s->obj, len, 100.0f);
                    FUN_001ca4e8(s->obj, 0);
                }
            } else if (in->btn & D_003FACF8[s->obj->idx]) {
                if (held) {
                    if (D_006C2D60[s->obj->idx].fB4) {
                        s32 ang;
                        f32 k;

                        cx = 0;
                        cy = 0;
                        ang = VCALL(PFI, s->obj, 0x18);
                        {
                            V3 *a = POS(s->obj);

                            v2set(&s10.w, a->x, POS(s->obj)->y);
                        }
                        {
                            f32 c = FUN_00142c98(ang);

                            v2set(&s20.w, c, FUN_00142d50(ang));
                        }
                        v2norm(&s20.w, &s30.w);
                        k = 20.0f;
                        v2scale(&s40.w, &s20.w, k);
                        v2add(&s30.w, &s10.w, &s40.w);
                        s10.w = s30.w;
                        if (!FUN_00192620(FUN_001924c8(&s10.w, &cx, &cy), 1, -1)) {
                            f32 z = POS(s->obj)->z;
                            f32 g;

                            v3set(&s30.v, s10.w.x, s10.w.y, z);
                            g = FUN_001b5610(D_003F7368, &s30.v, RADIUS);
                            if (g - 18.0f < z && z < g + 18.0f) {
                                f32 d;

                                v50 = *POS(s->obj);
                                v50.z += 48.0f;
                                v3set(&v60, s20.w.x, s20.w.y, 0.0f);
                                d = RADIUS + k;
                                v3set(&v70, v50.x + v60.x * d, v50.y + v60.y * d, v50.z + v60.z * d);
                                v3sub(&v80, &v70, &v50);
                                if (FUN_001bc138(D_003F7368, &v50, &v80, 0xF, 1.0f) == -1.0f
                                    && FUN_001b6210(D_003F7368, &s30.v, 0xF, RADIUS * 4.0f) == 0.0f) {
                                    char *t;

                                    {
                                        Res *res = s->obj->anim[0x22].res;
                                        s32 n = s->obj->pool.n;
                                        Play *p = &s->obj->pool.play[n];

                                        if (p->link) {
                                            p->link->f14 = 0;
                                            p->link = 0;
                                        }
                                        p->res = res;
                                        p->f8 = 0.0f;
                                        p->f10 = 0.0f;
                                        p->f18 = 0.0f;
                                        p->fC = 1.0f / 12.0f;
                                        p->f14 = 1.0f / 12.0f;
                                        p->mask = 0x2802;
                                        s->obj->pool.n = n + 1;
                                    }
                                    t = handle_target(&s0.h);
                                    FUN_00188fd0(t, actor_get_flags(handle_target(&s0.h)) & ~0x200);
                                    FUN_001ca4e8(s->obj, 3);
                                    s->start = D_003F736C;
                                    s->end = D_003F736C + 12;
                                }
                            }
                        }
                    }
                } else {
                    FUN_00106938(&s->obj->pool, s->obj->anim[0x25].res, 0x802, 0.02f, 0.1f);
                    FUN_001ca4e8(s->obj, 2);
                }
            } else if (in->btn & D_003FACF0[s->obj->idx]) {
                s10.v = *POS(s->obj);
                if (FUN_001b6210(D_003F7368, &s10.v, 8, 8.0f) == 0.0f) {
                    setstate(s->obj, 6);
                    s->obj->f5D4 = 0;
                }
            } else if ((in->btn & D_003FACE8[s->obj->idx]) || (in->btn & D_003FACE0[s->obj->idx])) {
                if (!held && !FROZEN) {
                    FUN_001ce040(s->obj->f4E8, 7, 1);
                    list_free_all(&s0.h);
                    return;
                }
            }
        }
        list_free_all(&s0.h);
    } else if (st == 2) {
        if (!lib_strcasecmp(*(char **)(TARGET + 0x2C), D_003D87B0)) {
            f32 v = 36.0f / (f32)(s32)(s->obj->anim[0x2F].res->time * 60.0f);
            char *p = VCALL(PFP, s->obj, 0x128);
            VEnt *e = VENT(p, 0x70);

            p += e->d;
            VRET(PFR, &s10.v, VCALL(PFP, s->obj, 0x128), 0x68);
            v3set(&s20.v, 0.0f, 0.0f, v);
            v3add(&s0.v, &s10.v, &s20.v);
            ((PFV)e->f)(p, &s0.v);
        }
        r = FUN_001c8be8(s->obj, 1.0f);
        FUN_001c5478(s->obj, 5, in, 0);
        if (r & 0x10) FUN_001cba28(s->obj, len, 0.0f);
        if (r & 0x20) FUN_001ca4e8(s->obj, 0);
    } else if (st == 3) {
        v3set(&s0.v, 0.0f, 0.0f, 0.0f);
        v2set(&s10.w, 0.0f, 0.0f);
        turn = 0;
        anim_advance(&s->obj->pool, 1.0f, &s0.v, &s10.w, &turn);
        if (D_003F736C > s->end - 2) {
            Pool *q = &s->obj->pool;

            q->play[q->n - 1].mask = 0;
            q->play[q->n - 1].fC = q->play[q->n - 1].f14 = -1.0f / 6.0f;
            FUN_001cba28(s->obj, len, 0.0f);
            FUN_001ca4e8(s->obj, 0);
        }
    } else if (st == 5) {
        r = FUN_001c8be8(s->obj, 1.0f);
        FUN_001c5478(s->obj, 5, in, 0);
        if (r & 0x10) FUN_001cb380(s->obj);
        if (r & 0x20) FUN_001ca4e8(s->obj, 0);
    }
    {
        Pool *q = &s->obj->pool;

        if (q->play[2].f10 > 0.05f) {
            if (r & 4) FUN_001c8b68(s->obj);
        } else if (q->play[1].f10 > 0.05f) {
            if (r & 1) FUN_001c8b68(s->obj);
        }
    }
}
