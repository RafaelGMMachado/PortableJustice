/* FUN_001ecbf8: atualização por quadro de Power::EffectGLPet; devolve 0 quando o efeito acaba. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico com a vtable em +0. */
typedef struct Obj {
    VEnt *vt;
} Obj;
typedef struct Handle {
    Obj *p;
} Handle;
typedef struct V3 {
    f32 x, y, z;
} V3;
/* Cronômetro: quadro da última leitura e segundos acumulados. */
typedef struct Timer {
    s32 last;
    f32 secs;
} Timer;
/* Dados do poder: nome e, em +0x48, o personagem. */
typedef struct Power {
    char name[0x48];
    u8 character;
} Power;
/* Power::EffectGLPet: animal criado pelo Lanterna Verde. */
typedef struct Pet {
    s32 f0;
    Handle target; /* 0x04 */
    VEnt *vt;      /* 0x08 */
    s32 kind;      /* 0x0C */
    Timer timer;   /* 0x10 */
    s32 life;      /* 0x18: quadros restantes */
    s32 sound;     /* 0x1C */
    f32 alpha;     /* 0x20 */
    s32 still;     /* 0x24 */
} Pet;

/* Contador global de quadros (membro de um objeto no C++). */
extern struct { s32 n; } D_003F736C;

extern Obj *handle_target(Handle *h);
extern f32 FUN_003837c0(Timer *t);

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 timer_get(Timer *t)
{
    t->secs += (f32)(D_003F736C.n - t->last) * (1.0f / 60.0f);
    t->last = D_003F736C.n;
    return FUN_003837c0(t);
}

static inline void set_alpha(Obj *o, f32 a)
{
    VEnt *e = &o->vt[16];
    ((void (*)(void *, f32))e->f)((char *)o + e->d, a);
}

extern s64 actor_get_flags(void *o);
extern void FUN_001a4038(s32 sound);
extern void FUN_00182110(Obj *o);

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

/* Retorno de V3 por valor: destino em a0. */
static inline void get_vel(V3 *r, Obj *o)
{
    VEnt *e = &o->vt[5];
    ((void (*)(V3 *, void *))e->f)(r, (char *)o + e->d);
}

static inline void vset(Obj *o, s32 n, u32 v)
{
    VEnt *e = &o->vt[n];
    ((void (*)(void *, u32))e->f)((char *)o + e->d, v);
}

static inline void destroy(Pet *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 Power_EffectGLPet_v2(Pet *self)
{
    Obj *o;
    V3 vel;
    f32 speed;
    Handle *h = &self->target;

    if (!h->p || (actor_get_flags(handle_target(h)) & 0x800000)) {
        destroy(self);
        return 0;
    }
    o = handle_target(h);
    set_alpha(o, fmin_(1.0f, timer_get(&self->timer) * 0.5f) * self->alpha);
    if (self->life < 60) {
        self->alpha *= 0.98f;
    }
    get_vel(&vel, vget(handle_target(h), 35));
    speed = vel.x * vel.x + vel.y * vel.y;
    if (self->still) {
        if (speed > 0.01f) {
            FUN_001a4038(self->sound);
            self->still = 0;
        }
    } else if (speed < 0.01f) {
        self->still = 1;
    }
    vset(vget(o, 39), 11, 0x78000000);
    if (--self->life < 0) {
        FUN_00182110(handle_target(h));
        destroy(self);
        return 0;
    }
    return 1;
}
