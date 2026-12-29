/* FUN_001e8ac0: gira as esferas, faz a cor pulsar e solta as partículas de cada uma. Nomes são hipóteses. */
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

#define FLASH 0xE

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

extern char D_006C3BF0[];

extern char D_006C3CF8[];

extern char D_006C3D50[];

extern V3 D_004D5838;

extern void *handle_target(Handle *);

extern f32 lib_cosf(f32);

extern f32 lib_sinf(f32);

extern s32 FUN_0018ac88(void);

extern s32 FUN_0018af88(s32);

extern void FUN_0018ad50(s32);

extern void FUN_0018adc8(s32, void *);

extern void FUN_0018ad88(s32);

extern void particle_add(void *, V3 *, V3 *, f32);

extern void FUN_001e8ac0(Protect *);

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

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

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

static inline void rnd_vec(V3 *v)
{
    v->x = 2.0f * frnd() - 1.0f;
    v->y = 2.0f * frnd() - 1.0f;
    v->z = 2.0f * frnd() - 1.0f;
}

static inline s32 has_orb(Protect *p, s32 i) { return (p->mask >> i) & 1; }

static inline void sub_bind(Sub *s)
{
    if (!FUN_0018af88(s->id)) {
        s->id = FUN_0018ac88();
        s->on = 1;
    }
    FUN_0018ad50(s->id);
    FUN_0018adc8(s->id, s->mat);
}

void FUN_001e8ac0(Protect *self)
{
    V3 t, vel, dir, r;
    Orb *e = self->orb;
    Sub *sub = &self->sub;
    f32 h = o_height(handle_target(&self->owner)) + 3.0f;
    f32 k;
    s32 scaled, i;

    sub_bind(sub);
    self->glow += self->glowStep;
    if (self->glow > 2.5f) {
        self->glow = 2.5f;
        self->glowStep = -self->glowStep;
    } else if (self->glow < 1.0f) {
        self->glow = 1.0f;
        self->glowStep = -self->glowStep;
    }
    scaled = 0;
    k = 0.0f;
    if (o_rad(handle_target(&self->owner)) != self->radius) {
        scaled = 1;
        k = o_rad(handle_target(&self->owner)) * 2.5f;
        k /= self->radius * 2.5f;
        self->radius = o_rad(handle_target(&self->owner));
    }
    for (i = 0; i < self->fl.b.count; i++, e++) {
        s32 bit = has_orb(self, i);
        f32 ang, dz, c, s, lo, hi, x, y, z;

        if (bit && !(self->fl.w & FLASH)) {
            y = e->mix;
            hi = 1.0f;
            lo = 0.0f;
            do {                /* sem o do/while, mixStep é lido antes de hi e lo */
                z = e->mixStep;
                e->mix = y + z;
            } while (0);
            if (e->mix >= hi) {
                e->mix = hi;
                e->mixStep = -e->mixStep;
            } else if (e->mix <= lo) {
                e->mix = lo;
                e->mixStep = -e->mixStep;
            }
        }
        ang = e->spin * 0.016666668f;
        dz = e->rise * 0.016666668f;
        c = lib_cosf(ang);
        s = lib_sinf(ang);
        v3_rot(&e->v, c, s);
        hi = e->mix;
        e->v.z += dz;
        lo = 10.0f;
        if (e->v.z <= lo) {
            e->v.z = 11.0f;
            e->mix = hi;        /* regrava o mesmo valor; o compilador apaga a leitura e a escrita */
            e->rise = -e->rise;
        } else if (e->v.z >= h) {
            e->v.z = h - 1.0f;
            e->rise = -e->rise;
        }
        if (scaled) {
            t = e->v;
            t.z = 0.0f;
            x = t.x;
            y = t.y;
            z = t.z;
            x *= k;
            y *= k;
            z *= k;
            v3_set(&t, x, y, z);
            e->v.x = t.x;
            e->v.y = t.y;
        }
        if (bit) {
            v3_set(&r, 0.0f, 0.0f, 0.0f);
            do {
                rnd_vec(&r);
            } while (v3_dot(&r, &r) > 1.0f);
            dir = r;
            v3_mul(&vel, &dir, 7.0f);
            v3_add(&t, &vel, &e->v);
            if (!(D_003F736C.n & 3))
                particle_add(D_006C3BF0, &t, &D_004D5838, 0.0f);
            v3_set(&vel, 0.0f, 0.0f, 50.0f);
            if (self->fade < D_003F736C.n)
                vel.z -= (f32)(D_003F736C.n - self->fade) / (f32)(u32)(self->start + self->time - self->fade) * vel.z;
            if (!(self->fl.w & FLASH))
                particle_add(D_006C3CF8, &e->v, &vel, 0.0f);
            else
                particle_add(D_006C3D50, &e->v, &vel, 0.0f);
        }
    }
    FUN_0018ad88(sub->id);
    if (self->fl.w & FLASH)
        self->fl.b.flash--;
}
