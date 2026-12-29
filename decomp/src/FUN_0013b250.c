/* FUN_0013b250 (EffectLassoCapture): atualizacao: pega a corda do heroi, tira da lista os alvos perdidos, conta o
   tempo, solta particulas ao longo da corda e puxa os alvos para o centro do grupo. Devolve 0 se o efeito acabou.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

/* no da corda e corda */
typedef struct Node { V3 pos; V3 vel; } Node;

typedef struct Rope {
    s32 count;
    char p04[0x10];
    Node *node;             /* 0x14 */
} Rope;

typedef struct Timer { s32 last; f32 t; } Timer;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x49C];
    Rope *rope;             /* 0x4A0 */
    char p4A4[0x2E0];
    s32 action;             /* 0x784 */
} Actor;

/* EffectLassoCapture (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 f0C;                /* 0x0C */
    s32 kind;               /* 0x10 */
    Timer time;             /* 0x14 */
    f32 radius;             /* 0x1C */
    Rope *rope;             /* 0x20 */
    Actor *hero;            /* 0x24 */
    s32 count;              /* 0x28 */
    s32 sound;              /* 0x2C */
    Handle target[11];      /* 0x30 */
    f32 scale;              /* 0x5C */
    s32 max;                /* 0x60 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))

/* delete this: destrutor virtual com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VE *e = (VE *)(self->vt + 0xA8);

        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern struct { u32 v; } D_003F7278; /* semente do gerador (objeto no C++) */

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

extern s32 D_003F75AC;
extern V3 D_004D5838;
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 sqrtf(f32);
static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

/* sorteia um vetor na esfera unitaria */
static inline void randvec(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    do {
        v->x = 2.0f * frand() - 1.0f;
        v->y = 2.0f * frand() - 1.0f;
        v->z = 2.0f * frand() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern void FUN_00196f30(void *, s32);
extern void FUN_00197608(void *, s32, void *, f32);
typedef struct Slot { char p00[0x30]; Handle h; } Slot;
extern s32 EffectBunny_type(void);
extern f32 FUN_003837c0(Timer *);
extern char D_004D5578[];
extern char D_004D5520[];

extern struct { s32 v; } D_003F736C; /* relogio do jogo (objeto no C++) */

#define TARGET(o, k) hget(&((Slot *)((Handle *)(o) + (k)))->h)

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }

/* consulta por typeid ao componente do ator (slot 0x150) */
static inline s32 is_b(void *t)
{
    VE *e = VENT(t, 0x20);
    char *self = (char *)t + e->d;

    return ((s32 (*)(void *, s32))e->f)(self, EffectBunny_type());
}

static inline void *hget(Handle *h) { return handle_target(h); }

/* avisa o componente de reacoes do alvo */
static inline void react(Handle *h, s32 what)
{
    void *t = vptr(vptr(handle_target(h), 0x120), 0x38);
    VE *e = VENT(t, 0x30);
    char *self = (char *)t + e->d;

    ((s32 (*)(void *, void *, s32))e->f)(self, handle_target(h), what);
}

static inline void get_vel(V3 *r, void *t) { VE *e = VENT(t, 0x28); ((void (*)(V3 *, void *))e->f)(r, (char *)t + e->d); }

static inline Rope *rope_of(Self *self) { return self->rope; }

static inline void tick(Timer *t)
{
    t->t += (f32)(D_003F736C.v - t->last) * 0.016666668f;
    t->last = D_003F736C.v;
}

/* espaco da pilha usado ora para um no, ora para dois vetores */
typedef union Tmp {
    Node n;
    struct { V3 a; f32 pad; V3 b; } v;
} Tmp;

s32 EffectLassoCapture_v2(Self *self)
{
    V3 mid, d;
    Tmp t0, t1;
    V3 r, v;
    Node n;
    V3 e;

    if (D_003F75AC && ((actor_get_flags(self->hero) & 0x800000) || self->hero->action == 0xC))
        goto end;
    if (!self->rope) {
        f32 len;

        if (!self->hero->rope)
            return 1;
        self->rope = self->hero->rope;
        self->f0C = self->rope->count;
        FUN_00196f30(self->rope, 100);
        len = vflt(handle_target(self->target), 0x28) * 0.5f;
        mid.x = 1.0f;
        mid.y = 0.0f;
        FUN_00197608(self->rope, 3, &mid, len);
    }
    {
        s32 i;

        for (i = 0; i < self->count; i++) {
            if ((actor_get_flags(TARGET(self, i)) & 0x800000) || is_b(vptr(TARGET(self, i), 0x150))
                || vint(vptr(TARGET(self, i), 0x130), 0x50)) {
                s32 j;

                for (j = i + 1; j < self->count; j++)
                    handle_set(&self->target[j - 1], handle_target(&self->target[j]));
                self->count--;
            }
        }
    }
    if (!self->count)
        goto end;
    tick(&self->time);
    if (self->radius < FUN_003837c0(&self->time)) {
end:
        self_delete(self);
        return 0;
    }
    {
        s32 i;

        for (i = 0; i < self->count; i++)
            react(&self->target[i], 0x20);
    }
    {
        s32 i;

        for (i = 0; i < rope_of(self)->count - 1; i++) {
            f32 len, s;
            s32 next = i + 1;

            t0.n = self->rope->node[next];
            t1.n = self->rope->node[i];
            v3_sub(&d, &t0.n.pos, &t1.n.pos);
            len = v3_len(&d);
            for (s = 0.0f; s < len; s += 3.0f) {
                if (frand() < 0.02f) {
                    randvec(&v);
                    r = v;
                    v3_mul(&t1.v.a, &r, 8.0f);
                    n = self->rope->node[i];
                    v3_add(&t0.v.b, &t1.v.a, &n.pos);
                    e = d;
                    v3_mul(&v, &e, s / len);
                    v3_add(&t0.v.a, &t0.v.b, &v);
                    if (frand() < 0.9f)
                        particle_add(D_004D5578, &t0.v.a, &D_004D5838, 0.0f);
                    else
                        particle_add(D_004D5520, &t0.v.a, &D_004D5838, 0.0f);
                }
            }
        }
    }
    v3_zero(&mid);
    {
        s32 i;

        for (i = 0; i < self->count; i++)
            v3_inc(&mid, POS(handle_target(&self->target[i])));
    }
    v3_scale(&mid, 1.0f / (f32)self->count);
    {
        s32 i;

        for (i = 0; i < self->count; i++) {
            void *t;

            v3_sub(&d, &mid, POS(handle_target(&self->target[i])));
            t = vptr(handle_target(&self->target[i]), 0x118);
            {
                VE *ve = VENT(t, 0x30);
                char *me = (char *)t + ve->d;
                void *o = handle_target(&self->target[i]);
                V3 *vel = &t1.v.a;

                get_vel(vel, vptr(handle_target(&self->target[i]), 0x118));
                v3_mul(&t0.v.b, &t1.v.a, 0.9f);
                r = d;
                v3_mul(&t1.v.b, &r, 1.5f);
                v3_add(&t0.v.a, &t0.v.b, &t1.v.b);
                ((void (*)(void *, void *, V3 *))ve->f)(me, o, &t0.v.a);
            }
        }
    }
    return 1;
}
