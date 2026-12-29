/* FUN_001ed818 (EffectGLHammer): desenha o martelo e o alvo girando no chao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0x25A];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Actor;

typedef struct Mat34 { f32 v[9]; V3 pos; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;

/* EffectGLHammer (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x004 */
    char *vt;               /* 0x008 */
    Actor *hero;            /* 0x00C */
    s32 level;              /* 0x010 */
    void *obj;              /* 0x014 */
    void *tex;              /* 0x018 */
    V3 pos;                 /* 0x01C */
    V3 off;                 /* 0x028 */
    V3 dir;                 /* 0x034 */
    V3 axis;                /* 0x040 */
    V3 fwd;                 /* 0x04C */
    Mat34 mtx;              /* 0x058 */
    f32 ground;             /* 0x088 */
    s32 f8C;
    char trail[0x58];       /* 0x090 */
    char emitter[0x30];     /* 0x0E8 */
    V3 emitPos;             /* 0x118 */
    char p124[0x34];
    s32 state;              /* 0x158 */
    f32 ang;                /* 0x15C */
    f32 speed;              /* 0x160 */
    f32 scale;              /* 0x164 */
    f32 base;               /* 0x168 */
    f32 damage;             /* 0x16C */
    f32 f170;               /* 0x170 */
    f32 radius;             /* 0x174 */
    f32 len;                /* 0x178 */
    V3 org;                 /* 0x17C */
    V3 f188;                /* 0x188 */
    s32 f194;               /* 0x194 */
    s32 ticks;              /* 0x198 */
    s32 grow;               /* 0x19C */
    void *markTex;          /* 0x1A0 */
    void *markObj;          /* 0x1A4 */
    V3 mark;                /* 0x1A8 */
    s32 alpha;              /* 0x1B4 */
    s32 push;               /* 0x1B8 */
    s32 stun;               /* 0x1BC */
    f32 force;              /* 0x1C0 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
extern s32 D_003F736C;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
extern void FUN_001430c8(Mat34 *, V3 *, s16, f32);
extern void FUN_00172608(C4 *);
extern void FUN_00172710(void);
extern void FUN_00172898(void);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea10(void);
extern void FUN_0017ea50(void);
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);

/* espaco da pilha usado ora para um vetor, ora para a cor */
typedef union Tmp { V3 v; C4 c; } Tmp;

static inline void mat_clear(Mat34 *m) { lib_memset(m, 0, 0x30); }

void Power_EffectGLHammer_v1(Self *self)
{
    Mat34 m;
    Mat34 *p = &m;
    Tmp t;
    V3 d;
    Mat34 a, b;
    Mat34 *pa, *pb;
    C4 col;
    V3 e;

    lib_memset(p, 0, 0x30);
    t.v = self->pos;
    d = self->dir;
    FUN_00143180(p, &t.v, &d, self->scale);
    FUN_0017e9c8(0x60);
    t.v = self->pos;
    gs_send_registers(self->obj, self->tex, 1, &t.v, p, 0, -1, 0, 0);
    FUN_0017ea50();
    mat_clear(&a);
    pa = &a;
    FUN_00140fb0(pa);
    t.v = self->mark;
    FUN_001430c8(pa, &t.v, D_003F736C * 250, 6.0f);
    mat_clear(&b);
    pb = &b;
    FUN_00140fb0(pb);
    FUN_00141bf0(pb, 1, -0x8000);
    FUN_00141618(pa, pb, pa);
    col.r = 50;
    col.g = 200;
    col.b = 50;
    col.a = self->alpha;
    t.c = col;
    FUN_00172608(&t.c);
    FUN_00172710();
    FUN_0017ea10();
    e = self->mark;
    gs_send_registers(self->markObj, self->markTex, 4, &e, pa, 0, -1, 0, 0);
    FUN_0017ea50();
    FUN_00172898();
}
