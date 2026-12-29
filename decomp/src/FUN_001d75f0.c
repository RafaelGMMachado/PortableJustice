/* FUN_001d75f0: segundo impulso do salto de um heroi: da a velocidade para cima, toca o som, escolhe a animacao
 * e marca o fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Clip { s32 f0; void *res; } Clip;
typedef struct Aux { char p0[0x20]; s32 f20; } Aux;
typedef struct Sub { char p0[0xC]; char *vt; } Sub;

typedef struct Obj {
    char *vt;
    char p4[0xC];
    u8 blend;               /* 0x010 */
    char p11[0x5B];
    s32 f6C;                /* 0x06C */
    char p70[0x38];
    char pool[0x1B8];       /* 0x0A8 */
    Clip *clips;            /* 0x260 */
    char p264[0x104];
    s32 idx;                /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x27];
    u8 f407;                /* 0x407: bit 0 = no chao */
    char p408[0x1F0];
    char f5F8[0x38];        /* 0x5F8 */
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Sub *sub[22];           /* 0x72C */
    s32 cur;                /* 0x784 */
    char p788[4];
    s32 state;              /* 0x78C */
    char p790[0xA0];
    Aux *f830;              /* 0x830 */
} Obj;

typedef struct Jump {
    Obj *obj;
    s32 start;              /* 0x04 */
    s32 end;                /* 0x08 */
    s32 fC;
    s32 phase;              /* 0x10 */
    s32 frames;             /* 0x14 */
    s32 attack;             /* 0x18 */
    s32 since;              /* 0x1C */
    s32 until;              /* 0x20 */
    s32 move;               /* 0x24 */
    s32 f28;
    s32 busy;               /* 0x2C */
} Jump;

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
#define STATS(o) VCALL(PFP, o, 0x150)

extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_0010a600(void *, s32);
extern s32 FUN_0010a640(void *);
extern void FUN_001ca590(Obj *);
extern s32 FUN_001ca4f0(void *);
extern s32 FUN_001ccca8(s32);
extern void FUN_001cd760(Obj *);
extern void FUN_001d4a80(void *);
extern void FUN_001f6300(void *, s32);
extern void debug_print(s32, const char *, ...);

extern char D_003D8380[];
extern s32 D_003F736C;
extern f32 D_003F737C;
extern void *D_003FABF8;
extern Hero D_006C2D60[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline s32 setstate(Obj *o, s32 n) {
    Sub *t = o->sub[o->cur];
    VEnt *e = (VEnt *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n)) return 0;
    o->state = n;
    return 1;
}

void FUN_001d75f0(Jump *s)
{
    V3 v, c;
    void *res;
    s32 id;
    s32 special;

    s->phase = 2;
    FUN_001cd760(s->obj);
    if (D_006C2D60[s->obj->idx].id == 4) {
        {
            VEnt *e = VENT(s->obj, 0x10);
            char *o = (char *)s->obj + e->d;
            V3 *p = POS(s->obj);

            v3set(&c, 0.0f, 0.0f, 12.0f);
            v3add(&v, p, &c);
            ((PFV1)e->f)(o, &v);
        }
        s->attack = 0;
        s->obj->f630 = 0;
        s->busy = 0;
        setstate(s->obj, 10);
        return;
    }

    v3set(&v, 0.0f, 0.0f, 36.0f);
    if (D_006C2D60[s->obj->idx].id == 4)
        v.z = 44.0f;
    VCALL2(PFV2, BODY(s->obj), 0x30, s->obj, &v);

    special = 0;
    if (D_006C2D60[s->obj->idx].id == 5 || D_006C2D60[s->obj->idx].id == 7 || D_006C2D60[s->obj->idx].id == 8)
        special = 1;
    if (special) {
        FUN_001f6300(s->obj->f830, 1);
        s->obj->f830->f20 = 0;
    }
    if (!FUN_001ccca8(s->obj->idx) && FUN_0010a640(D_003FABF8) <= 0)
        FUN_0010a600(D_003FABF8, 1);

    s->start = D_003F736C;
    if (FUN_001ca4f0(s->obj) == 1)
        res = s->obj->clips[29].res;
    else if (FUN_001ca4f0(s->obj) == 4)
        res = s->obj->clips[51].res;
    else
        res = s->obj->clips[22].res;
    if (!res)
        debug_print(0x40000, D_003D8380);
    s->end = D_003F736C + FUN_001085f8(res);
    s->busy = 0;
    VCALL1(PFVF, BODY(s->obj), 0x50, -D_003F737C / 60.0f);
    if (res) {
        id = D_006C2D60[s->obj->idx].id;
        if (id == 9 || id == 10 || id == 12)
            FUN_00106a88(0.1f, s->obj->pool, res, 2054);
        else
            FUN_00106938(s->obj->pool, res, 2050, 0.073f, 0.15f);
        if (D_006C2D60[s->obj->idx].id != 2 && ((s->obj->f407 ^ 1) & 1))
            return;
        FUN_001ca590(s->obj);
        s->obj->f3DC = 1;
    }
    FUN_001d4a80(s->obj->f5F8);
}
