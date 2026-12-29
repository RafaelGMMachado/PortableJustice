/* FUN_001e85f8: distribui as esferas em volta do dono conforme o nível: 6, 7 ou 8 no anel de fora e, do nível 4
   em diante, mais 6 no de dentro, girando ao contrário. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de lista de atores (e de controle dos handles). */
typedef struct Node { struct Node *next; s32 f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x780];
    s32 state;              /* 0x784 */
} Actor;

/* Referencial das partículas: em uso, número e matriz 3x4. */
typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;

/* Uma esfera do escudo. */
typedef struct Orb {
    V3 v;                   /* 0x00: posição em relação ao dono */
    void *tex;              /* 0x0C */
    f32 spin;               /* 0x10: rad/s */
    f32 rise;               /* 0x14: unidades/s */
    f32 size;               /* 0x18 */
    f32 mix;                /* 0x1C: mistura das duas cores, 0 a 1 */
    f32 mixStep;            /* 0x20 */
} Orb;

typedef union Flags {
    struct {
        u32 on : 1;
        u32 flash : 3;      /* quadros em que pisca depois de um golpe */
        u32 done : 1;
        u32 pad5 : 3;
        u32 count : 4;
    } b;
    u32 w;                  /* os testes são feitos na palavra inteira */
} Flags;

/* Power::BuffProtect */
typedef struct Protect {
    s32 f00;
    Handle owner;           /* 0x004 */
    void *vt;               /* 0x008 */
    s32 f0C;
    s32 time;               /* 0x010: duração, em quadros */
    s32 start;              /* 0x014 */
    u8 level;               /* 0x018 */
    s32 f1C;
    f32 total;              /* 0x020: dano que o escudo absorve */
    f32 burst;              /* 0x024: dano da explosão final */
    f32 boost;              /* 0x028 */
    s32 fade;               /* 0x02C: quadro em que o brilho começa a cair */
    s32 sound;              /* 0x030 */
    Orb orb[14];            /* 0x034 */
    s16 mask;               /* 0x22C: esferas vivas */
    Sub sub;                /* 0x230 */
    Flags fl;               /* 0x268 */
    f32 alpha;              /* 0x26C */
    f32 glow;               /* 0x270 */
    f32 glowStep;           /* 0x274 */
    f32 taken;              /* 0x278 */
    f32 radius;             /* 0x27C */
    s32 ring[13];           /* 0x280 */
    Handle near;            /* 0x2B4: lista dos atores por perto */
    f32 perOrb;             /* 0x2B8 */
} Protect;

extern void *D_003A9E00[4];

extern struct { s32 n; } D_003F736C;

extern struct { u32 n; } D_003F7278;

extern void *handle_target(Handle *);

extern f32 lib_cosf(f32);

extern f32 lib_sinf(f32);

extern void FUN_001e85f8(Protect *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline f32 o_rad(void *o)
{
    VE *e = VENT(o, 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 o_height(void *o)
{
    VE *e = VENT(o, 0x38);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

/* Gira (x, y) dados o cosseno e o seno. */
static inline void v3_rot(V3 *v, f32 c, f32 s)
{
    f32 x = v->x * c + v->y * s;
    f32 y = -v->x * s + v->y * c;

    v->x = x;
    v->y = y;
}

static inline u32 rnd(void)
{
    D_003F7278.n = D_003F7278.n * 0x19660D + 0x3C6EF35F;
    return D_003F7278.n >> 16;
}

static inline f32 frnd(void) { return (f32)(s32)rnd() * 0.000015258789f; }

static inline s32 level_of(Protect *p) { return p->level; }

void FUN_001e85f8(Protect *self)
{
    V3 axis, t, c1, c2;
    Orb *e = self->orb;
    Actor *o = handle_target(&self->owner);
    f32 r, h, ang, step;
    s32 i;

    r = o_rad(o);
    self->radius = r;
    r *= 2.5f;
    h = o_height(o) + 3.0f;
    self->fl.b.count = 6;
    if (level_of(self) == 2)
        self->fl.b.count = 7;
    else if (level_of(self) >= 3)
        self->fl.b.count = 8;
    v3_set(&axis, 1.0f, 0.0f, 0.0f);
    step = 6.2831855f / (f32)(s32)self->fl.b.count;
    ang = step;
    for (i = 0; i < self->fl.b.count; i++) {
        f32 c, s;

        c1 = axis;
        v3_mul(&t, &c1, r);
        e->v = t;
        e->v.z = h * 0.5f;
        c = lib_cosf(ang);
        s = lib_sinf(ang);
        v3_rot(&e->v, c, s);
        ang += step;
        e->spin = 3.1415927f;
        e->rise = 0.0f;
        e->tex = D_003A9E00[i % 4];
        e->size = 4000.0f;
        e->mix = frnd();
        e->mixStep = 0.01f;
        self->mask |= 1 << i;
        e++;
    }
    if (level_of(self) >= 4) {
        ang = 0.5235988f;
        step = 1.0471976f;
        for (i = 0; i < 6; i++) {
            f32 c, s;

            c2 = axis;
            v3_mul(&t, &c2, r * 0.65f);
            e->v = t;
            e->v.z = 10.0f;
            c = lib_cosf(ang);
            s = lib_sinf(ang);
            v3_rot(&e->v, c, s);
            e->spin = -3.1415927f;
            e->rise = level_of(self) == 5 ? h * 0.5f : 0.0f;
            ang += step;
            e->size = 2500.0f;
            e->tex = D_003A9E00[i % 4];
            e->mix = frnd();
            e->mixStep = 0.01f;
            self->mask |= 1 << (self->fl.b.count + i);
            e++;
        }
        self->fl.b.count += 6;
    }
}
