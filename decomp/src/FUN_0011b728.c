#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { void *p; } Handle;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Info;

typedef struct Self {
    s32 f0;
    Handle owner;
    VEnt *vt;
    s32 fC[8];
    f32 acc;
    s32 count;
    s32 last;
    s32 start;
    Handle target;
} Self;

typedef void *(*GetFn)(void *);
typedef void (*DtorFn)(void *, s32);

extern s32 D_003F736C;

extern Base *handle_target(Handle *);
extern s64 actor_get_flags(Base *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern void FUN_001578e0(void *, void *, V3 *, s32, Info *, void *, f32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, s32 *, void *);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline void *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((GetFn)e->f)(SELFP(o, e));
}

static inline void destroy(Self *self)
{
    if (self) {
        VEnt *e = VENT(self, 0xA8);

        ((DtorFn)e->f)(SELFP(self, e), 3);
    }
}

static inline void hit(Self *self)
{
    Base *o = handle_target(&self->owner);

    FUN_00163408(self->acc, self->acc, o, handle_target(&self->target), 0x10, 0, 0, 0, 0);
}

/* Atualiza um efeito preso ao ator: acumula dano por quadro e o aplica a cada 60 (nomes sao hipoteses). */
s32 EffectOnFire_v2(Self *self)
{
    Handle *h = &self->owner;
    Info info;
    V3 pos;
    V3 *pp;
    void *a;
    void *b;

    lib_memset(&info, 0, 0x30);
    FUN_00259510(handle_target(h), &info);
    a = vget((Base *)vget(handle_target(h), 0x138), 0x10);
    b = vget((Base *)vget((Base *)vget(handle_target(h), 0x120), 0x40), 0x58);
    pos = *(V3 *)vget(handle_target(h), 0x8);
    pp = &pos;
    FUN_001578e0(a, b, pp, -0x4000, &info, vget((Base *)vget(handle_target(h), 0x138), 0x30), 1.0f);
    self->last = D_003F736C;
    if (!(actor_get_flags(handle_target(h)) & 0x800000)) {
        *&self->acc += 0.41666666f;
        if ((D_003F736C - self->start) % 60 == 0) {
            hit(self);
            self->acc = 0.0f;
        }
    } else {
        self->acc = 0.0f;
        self->count = 0;
    }
    if (--self->count <= 0) {
        if (!(actor_get_flags(handle_target(h)) & 0x800000) && self->acc > 0.0f) {
            hit(self);
            self->acc = 0.0f;
        }
        destroy(self);
    }
    return 1;
}
