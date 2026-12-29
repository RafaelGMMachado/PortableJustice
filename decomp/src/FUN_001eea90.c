/* FUN_001eea90: Power::EffectFlashEvade, estado 1 (com alvo): leva o dono para junto do alvo, parando em porta fechada,
   e o põe atrás dele se os dois não estiverem alinhados. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8A68, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct V2 { f32 x, y; } V2;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct StrRef { char *p; } StrRef;

/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260: pacotes de recursos */
    char p264[0x104];
    s32 player;             /* 0x368 */
} Actor;

/* Power::EffectFlashEvade */
typedef struct Evade {
    s32 f00;
    Handle owner;           /* 0x04 */
    void *vt;               /* 0x08 */
    s32 f0C;
    Handle target;          /* 0x10 */
    s32 end;                /* 0x14: quadro em que acaba */
    s32 timer;              /* 0x18: quadro em que a animação acaba */
    s32 state;              /* 0x1C */
    V3 from;                /* 0x20 */
    V3 to;                  /* 0x2C */
    void *sound;            /* 0x38 */
    f32 damage;             /* 0x3C */
    s32 lastSound;          /* 0x40: quadro do último som de passo */
} Evade;

extern StrRef D_003F8A68;

extern s32 D_003F736C;

extern void *handle_target(Handle *);

/* No EE a ordem dos moves pede o float em segundo; os registradores são os mesmos. */
#ifdef __mips__
extern s32 FUN_001f4ba0(void *, f32, char *, char *, s32, s32, void *);
#define PLAY(o, a, b, c, d, e, t) FUN_001f4ba0(o, t, a, b, c, d, e)
#else
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);
#define PLAY(o, a, b, c, d, e, t) FUN_001f4ba0(o, a, b, c, d, e, t)
#endif

extern f32 sqrtf(f32);

extern f32 lib_acosf(f32);

extern char D_003D9AD0[];

extern char D_006C3F08[];

extern s64 actor_get_flags(void *);

extern s32 lib_fixunssfsi(f32);

extern f32 FUN_00142c98(s32);

extern f32 FUN_00142d50(s32);

extern void FUN_00182890(V3 *, V3 *, Actor **, s32);

extern void FUN_00181bd0(void);

extern s32 lib_strcasecmp(char *, char *);

extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);

extern s32 FUN_00185af8(Actor *, Actor *, V2 *);

extern s32 FUN_001856a0(Actor *, Actor *, V2 *);

extern s32 FUN_001a43f8(void *, void *, f32);

extern void FUN_001346e8(void *, void *, V3 *, V3 *);

extern void FUN_001ef490(Evade *);

extern s32 FUN_001ee8a0(Evade *);

extern void FUN_001efd28(Evade *);

extern void FUN_001eea90(Evade *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* Raiz inversa aproximada pelos bits do float. */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_norm(V3 *v) { v3_scale(v, rsqrt(v3_dot(v, v))); }

static inline s32 o_yaw(void *o)
{
    VE *e = VENT(o, 0x18);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 o_rad(void *o)
{
    VE *e = VENT(o, 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 fclamp(f32 x, f32 lo, f32 hi)
{
    if (x > hi)
        x = hi;
    else if (x < lo)
        x = lo;
    return x;
}

static inline void destroy(Evade *self)
{
    if (self) {
        VE *e = VENT(&self->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

void FUN_001eea90(Evade *self)
{
    V3 pos;
    V3 dest;
    V3 a;
    V3 b;
    V3 c;
    V3 e;
    V3 lo;
    V3 hi;
    V3 v;
    Actor *near[32];
    V3 step;
    V2 push;
    V3 g;
    Handle *h;

    if (D_003F736C >= self->end) {
        s32 k = PLAY(handle_target(&self->owner), D_003F8A68.p, D_003F8A68.p, 1, 0x802, 0, 0.2f);

        self->end = D_003F736C + k;
        self->state = 2;
    } else if (!(h = &self->owner)->p || (actor_get_flags(handle_target(h)) & 0x800000) || !self->target.p
               || (actor_get_flags(handle_target(&self->target)) & 0x800000)) {
        destroy(self);
    } else if (FUN_001ee8a0(self)) {
        destroy(self);
    } else {
        Actor *o;
        V3 *q;
        s32 yawT;
        s32 yawO;
        f32 rad;
        f32 dist;
        f32 ang;

        rad = fmax_s(o_rad(handle_target(&self->target)), o_rad(handle_target(&self->owner)));
        pos = *o_pos(handle_target(&self->owner));
        q = o_pos(handle_target(&self->target));
        v3_sub(&c, &pos, o_pos(handle_target(&self->target)));
        v3_norm(&c);
        b = c;
        v3_mul(&a, &b, rad);
        v3_add(&dest, q, &a);
        v3_sub(&a, &dest, &pos);
        dist = v3_len(&a);
        v3_scale(&a, 1.0f / dist);
        o = handle_target(&self->owner);
        yawT = o_yaw(handle_target(&self->target));
        yawO = o_yaw(o);
        v3_set(&b, FUN_00142c98(yawT), FUN_00142d50(yawT), 0.0f);
        v3_set(&e, FUN_00142c98(yawO), FUN_00142d50(yawO), 0.0f);
        ang = lib_acosf(fclamp(v3_dot(&e, &b), -1.0f, 1.0f));
        if (rad < dist) {
            Actor *door = 0;
            Actor **p;
            f32 len;
            f32 d;

            {
                V3 *r = o_pos(o);

                v3_set(&hi, 500.0f, 500.0f, 500.0f);
                v3_sub(&lo, r, &hi);
            }
            {
                V3 *r = o_pos(o);

                v3_set(&v, 500.0f, 500.0f, 500.0f);
                v3_add(&hi, r, &v);
            }
            FUN_00182890(&lo, &hi, near, 32);
            FUN_00181bd0();
            for (p = near; *p; p++) {
                Actor *t = *p;

                if ((actor_get_flags(t) & ((s64)0x8000 << 26)) && !lib_strcasecmp(D_003D9AD0, t->name)) {
                    door = t;
                    break;
                }
            }
            v3_sub(&v, &dest, &pos);
            len = sqrtf(v.x * v.x + v.y * v.y);
            v3_norm(&v);
            step = v;
            for (d = 0.0f; d < len; d += o_rad(o)) {
                f32 fps = 60.0f;

                v3_mul(&step, &v, fps);
                FUN_00186828(o, &step, o, 1, 0, 0);
                if (door) {
                    push.x = 0.0f;
                    push.y = 0.0f;
                    if (actor_get_flags(door) & 0x2000) {
                        if (FUN_00185af8(o, door, &push)) {
                            v3_set(&g, push.x * fps, push.y * fps, 0.0f);
                            FUN_00186828(o, &g, 0, 0, 0, 0);
                        }
                    } else if (FUN_001856a0(o, door, &push)) {
                        v3_set(&g, push.x * fps, push.y * fps, 0.0f);
                        FUN_00186828(o, &g, 0, 0, 0, 0);
                    }
                }
                if (D_003F736C - self->lastSound >= 21) {
                    FUN_001a43f8(self->sound, o, 1.0f);
                    self->lastSound = D_003F736C;
                }
                FUN_001efd28(self);
                if (rad + rad < dist)
                    FUN_001346e8(D_006C3F08, handle_target(&self->owner), &pos, &dest);
            }
        }
        if (ang > 1.0471976f) {
            pos = *o_pos(o);
            q = o_pos(handle_target(&self->target));
            v3_set(&v, -FUN_00142c98(yawT), -FUN_00142d50(yawT), 0.0f);
            v3_mul(&hi, &v, rad);
            v3_add(&lo, q, &hi);
            dest = lo;
            v3_sub(&hi, &dest, &pos);
            v3_mul(&lo, &hi, 60.0f);
            FUN_00186828(o, &lo, o, 1, 0, 0);
            FUN_001efd28(self);
        }
        FUN_001ef490(self);
    }
}
