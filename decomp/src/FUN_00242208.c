/* FUN_00242208 (SpellBirdOfPrey): atualiza o rastro na ponta da corda, com 2,5 unidades para cada lado. Nomes são hipóteses. */
#include "../include/common.h"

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
extern void FUN_0018e058(s32, V3 *, V3 *, f32);
extern void FUN_001970f8(V3 *, Rope *, f32);
extern V3 FUN_001894d0(void *, s32);

#ifdef __mips__
static inline void rope_tip(V3 *o, Rope *r) { FUN_001970f8(o, r, 1.0f); }
#else /* FUN_001970f8 escreve a posição e a direção: 24 bytes */
static inline void rope_tip(V3 *o, Rope *r) { struct { V3 pos, dir; } n; FUN_001970f8(&n.pos, r, 1.0f); *o = n.pos; }
#endif
static inline void side_of(V3 *r, Actor *o) { v3_set(r, FUN_00142d50(o->ang), -FUN_00142c98(o->ang), 0.0f); }

void FUN_00242208(Self *self)
{
    if (self->trail) {
        V3 p;
        V3 side; /* também recebe o ponto da corda e o da mão */
        V3 a;    /* também recebe a direção lateral */
        V3 b;

        rope_tip(&side, &self->rope);
        p = side;
        if (!self->state) {
            side = FUN_001894d0(self->o, 19);
            p = side;
        }
        side_of(&a, self->o);
        v3_mul(&side, &a, 2.5f);
        FUN_0018e058(self->trail, ({ v3_sub(&a, &p, &side); &a; }), ({ v3_add(&b, &p, &side); &b; }), 1.0f);
    }
}
