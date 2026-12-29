/* FUN_00241730 (SpellBirdOfPrey): desenha o gancho na ponta da corda e a corda. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* corda (sistema de pontos) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    s32 f4;
    f32 len;                /* 0x08 */
    char p0C[8];
    Node *nodes;            /* 0x14 */
    V3 target;              /* 0x18 */
    s32 state;              /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct SpellBirdOfPrey {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    Rope rope;              /* 0x34 */
    s32 end;                /* 0xB4 */
    void *anim;             /* 0xB8 */
    void *model;            /* 0xBC */
    void *tex;              /* 0xC0 */
    Actor *target;          /* 0xC4: handle */
    s32 trail;              /* 0xC8 */
} SpellBirdOfPrey;

typedef SpellBirdOfPrey Self;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
static inline void heading(V3 *r, Actor *o)
{
    f32 c = FUN_00142c98(o->ang);
    f32 s = FUN_00142d50(o->ang);

    v3_set(r, c, s, 0.0f);
}

extern void *lib_memset(void *, s32, s32);
extern void FUN_001970f8(V3 *, Rope *, f32);
extern void FUN_00143180(Mat *, BYREF(V3), BYREF(V3), f32);
extern void FUN_00140fb0(Mat *);
extern void FUN_00142388(Mat *, f32, f32, f32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat *, void *, s32, s32, s32);
extern void FUN_00242518(Self *);

static inline void m_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
#ifdef __mips__
static inline void rope_at(V3 *o, Rope *r, f32 t) { FUN_001970f8(o, r, t); }
#else /* FUN_001970f8 escreve a posição e a direção: 24 bytes */
static inline void rope_at(V3 *o, Rope *r, f32 t) { struct { V3 pos, dir; } n; FUN_001970f8(&n.pos, r, t); *o = n.pos; }
#endif
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

void SpellBirdOfPrey_v5(Self *self)
{
    if (self->state == 1 && self->target) {
        Mat m;
        V3 dir;
        V3 p;
        /* o vetor oposto reaproveita a vaga da amostra da corda */
        union { Node n; V3 v; } u;
        Mat s;

        m_zero(&m);
        heading(&dir, self->o);
        rope_at(&u.n.pos, &self->rope, 1.0f);
        p = u.n.pos;
        v3_neg(&u.v, &dir);
        FUN_00143180(&m, BYREF_ARG(p), BYREF_ARG(u.v), 1.0f);
        m_zero(&s);
        FUN_00140fb0(&s);
        FUN_00142388(&s, 1.0f, 1.25f, 1.25f);
        FUN_00141618(&m, &s, &m);
        gs_send_registers(self->model, self->tex, 1, BYREF_ARG(p), &m, 0, -1, 0, 0);
        FUN_00242518(self);
    }
    if (self->state == 2 && self->target)
        FUN_00242518(self);
}
