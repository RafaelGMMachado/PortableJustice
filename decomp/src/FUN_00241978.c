/* FUN_00241978 (SpellBirdOfPrey): estado 0: mira e, no fim da animação, lança a corda. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F9034, 4");
asm(".extern D_003F9038, 4");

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

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }

/* vira o ator para um ponto (entrada 0x180 da vtable) */
typedef void (*PFLook)(void *, s32, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 sqrtf(f32);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
static inline void heading(V3 *r, Actor *o)
{
    f32 c = FUN_00142c98(o->ang);
    f32 s = FUN_00142d50(o->ang);

    v3_set(r, c, s, 0.0f);
}

extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

extern s32 D_003F736C;
extern char *D_003F9034, *D_003F9038;
extern void FUN_00242338(Self *);
extern V3 *FUN_00242890(V3 *, Self *);
extern void FUN_00242208(Self *);
extern void FUN_001970f8(V3 *, Rope *, f32);
extern void FUN_001974f0(Rope *, f32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);

/* std::max por referência */
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

void FUN_00241978(Self *self)
{
    V3 to;
    V3 d;       /* também recebe o deslocamento à frente do dono */
    V3 dir;
    V3 from;
    Node tip;

    FUN_00242338(self);
    if (self->target) {
        Actor *o = self->o;
        VE *e = VENT(o, 0x180);
        char *th = (char *)o + e->d;

        FUN_00242890(&to, self);
        ((PFLook)e->f)(th, 0, &to);
    }
    if (D_003F736C == self->end) {
        f32 t;

        if (self->target) {
            FUN_00242890(&to, self);
        } else {
            V3 *q = o_pos(self->o);

            heading(&dir, self->o);
            v3_mul(&d, &dir, 60.0f);
            v3_add(&to, q, &d);
        }
        {
            Rope *r = &self->rope;

            FUN_001970f8(&tip.pos, r, 0.0f);
            from = tip.pos;
            v3_sub(&d, &to, &from);
            t = v3_len(&d) / 48000.0f;
            FUN_001974f0(r, t);
        }
        {
            s32 lo = 2;
            s32 n = (s32)(t * 60.0f);

            self->end = D_003F736C + *imax(&lo, &n);
        }
        self->trail = FUN_0018de00(3, 1000, 0.15f, 2, 24, 8, 48, 60);
        FUN_00242208(self);
        FUN_00242208(self);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9034, 1), self->o, 1.0f);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9038, 1), self->o, 1.0f);
        self->state = 1;
    }
}
