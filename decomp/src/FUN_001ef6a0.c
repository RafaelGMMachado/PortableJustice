/* FUN_001ef6a0: Power::EffectFlashEvade, estado 3 (sem alvo): avança 36 unidades em linha reta, parando em porta fechada,
   e depois toca a chegada. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8A70, 4");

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

extern StrRef D_003F8A70;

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

extern s32 FUN_001ee8a0(Evade *);

extern void FUN_001efd28(Evade *);

extern void FUN_001ef6a0(Evade *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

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

static inline void destroy(Evade *self)
{
    if (self) {
        VE *e = VENT(&self->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

void FUN_001ef6a0(Evade *self)
{
    V3 dir;
    V3 lo;
    V3 hi;
    V3 t;
    V3 v;
    Actor *near[32];
    V3 step;
    V2 push;
    V3 g;

    if (FUN_001ee8a0(self)) {
        destroy(self);
    } else if (self->timer == 0) {
        V3 *from = &self->from;
        Actor *o = handle_target(&self->owner);
        Actor *door = 0;
        Actor **p;
        f32 len;
        f32 d;

        v3_set(&dir, FUN_00142c98(o_yaw(o)), FUN_00142d50(o_yaw(o)), 0.0f);
        self->from = *o_pos(o);
        t = dir;
        v3_mul(&hi, &t, 36.0f);
        v3_add(&lo, from, &hi);
        self->to = lo;
        {
            V3 *q = o_pos(o);

            v3_set(&hi, 500.0f, 500.0f, 500.0f);
            v3_sub(&lo, q, &hi);
        }
        {
            V3 *q = o_pos(o);

            v3_set(&v, 500.0f, 500.0f, 500.0f);
            v3_add(&hi, q, &v);
        }
        FUN_00182890(&lo, &hi, near, 32);
        FUN_00181bd0();
        for (p = near; *p; p++) {
            Actor *a = *p;

            if ((actor_get_flags(a) & ((s64)0x8000 << 26)) && !lib_strcasecmp(D_003D9AD0, a->name)) {
                door = a;
                break;
            }
        }
        v3_sub(&v, &self->to, &self->from);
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
                        break;
                    }
                } else if (FUN_001856a0(o, door, &push)) {
                    v3_set(&g, push.x * fps, push.y * fps, 0.0f);
                    FUN_00186828(o, &g, 0, 0, 0, 0);
                    break;
                }
            }
        }
        FUN_001a43f8(self->sound, o, 1.0f);
        self->timer = -1;
        FUN_001efd28(self);
    } else if (self->timer == -1) {
        s32 k = PLAY(handle_target(&self->owner), D_003F8A70.p, D_003F8A70.p, 1, 0x802, 0, 0.0f);

        self->timer = D_003F736C + k;
        self->to = *o_pos(handle_target(&self->owner));
        FUN_001346e8(D_006C3F08, handle_target(&self->owner), &self->from, &self->to);
    } else if (D_003F736C >= self->timer) {
        destroy(self);
    }
}
