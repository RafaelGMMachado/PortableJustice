/* FUN_001d79c8: comeca um ataque aereo: toca a animacao, zera a queda, calcula a duracao pela tabela de golpes e
 * pela velocidade do heroi. Nomes sao hipoteses. */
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

typedef struct Moves { char p0[1452]; } Moves;
typedef struct Move { s16 frames; s16 f2; s32 f4[3]; } Move;

extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_001be480(void *, void *, s32);
extern void FUN_001ca228(void *, f32);
extern void debug_print(s32, const char *, ...);

extern char *D_003A6638[];
extern char D_003D83A0[];
extern s32 D_003F736C;
extern Moves D_006C1DF8[];
extern Hero D_006C2D60[];

void FUN_001d79c8(Jump *s, s32 n)
{
    V3 v;
    Move m;
    f32 speed;
    void *res = s->obj->clips[n].res;

    if (!res) {
        debug_print(2048, D_003D83A0, n, D_003A6638[n], D_003F736C);
        return;
    }
    s->move = n;
    FUN_00106938(s->obj->pool, res, 2048, 0.1f, 0.2f);
    VCALL1(PFVF, BODY(s->obj), 0x50, 0.0f);
    VRET(PFR, &v, BODY(s->obj), 0x28);
    v.z = 0.0f;
    VCALL2(PFV2, BODY(s->obj), 0x30, s->obj, &v);
    FUN_001be480(&D_006C1DF8[s->obj->idx], &m, n);
    speed = VCALL(PFF, STATS(s->obj), 0x68);
    s->frames = (s32)((f32)m.frames / speed);
    FUN_001ca228(s->obj, 0.0f);
    if (D_006C2D60[s->obj->idx].id == 2) {
        if (VCALL(PFI, SKEL(s->obj), 0x40) & 1)
            s->obj->blend >>= 1;
        VCALL1(PFII, SKEL(s->obj), 0x48, 0);
        s->obj->f6C = 0;
    }
    s->since = D_003F736C;
    s->until = D_003F736C + FUN_001085f8(res) - 10;
}
