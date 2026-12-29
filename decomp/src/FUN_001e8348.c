/* FUN_001e8348: estoura uma esfera do escudo em 30 partículas e aumenta o ritmo do piscar do dono.
   Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de lista de atores (e de controle dos handles). */
typedef struct Node { struct Node *next; s32 f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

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

extern struct { s32 n; } D_003F736C;

extern struct { u32 n; } D_003F7278;

extern char D_006C3C48[];

extern char D_006C3CA0[];

extern void *handle_target(Handle *);

extern s32 lib_fixunssfsi(f32);

extern void particle_add(void *, V3 *, V3 *, f32);

extern s32 FUN_001f61d8(void *, s32, s32);

extern s32 FUN_001e7a20(Protect *);

extern void FUN_001e8348(Protect *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

/* Raiz inversa aproximada pelos bits do float. */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline u32 rnd(void)
{
    D_003F7278.n = D_003F7278.n * 0x19660D + 0x3C6EF35F;
    return D_003F7278.n >> 16;
}

static inline f32 frnd(void) { return (f32)(s32)rnd() * 0.000015258789f; }

static inline void rnd_vec(V3 *v)
{
    v->x = 2.0f * frnd() - 1.0f;
    v->y = 2.0f * frnd() - 1.0f;
    v->z = 2.0f * frnd() - 1.0f;
}

void FUN_001e8348(Protect *self, s32 idx)
{
    V3 pos, vel, dir, t;
    V3 *p;
    s32 i, n;

    for (i = 0; i < 30; i++) {
        v3_add(&pos, o_pos(handle_target(&self->owner)), &self->orb[idx].v);
        rnd_vec(&t);
        p = &t;
        v3_scale(p, rsqrt(t.x * t.x + t.y * t.y + t.z * t.z));
        dir = *p;
        v3_mul(&vel, &dir, 15.0f);
        if (vel.z < 0.0f)
            vel.z = -vel.z;
        particle_add((i & 3) ? D_006C3C48 : D_006C3CA0, &pos, &vel, 0.0f);
    }
    self->mask &= ~(1 << idx);
    n = self->fl.b.count - FUN_001e7a20(self);
    FUN_001f61d8(self->ring, n + 1, n + 7);
}
