/* FUN_001f3838: Power::EffectStanceOfSteel, atualização por quadro; devolve 0 quando o efeito acaba. Nomes são hipóteses. */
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
/* Power::EffectStanceOfSteel */
typedef struct Stance {
    s32 f0;
    Handle target; /* 0x04 */
    VEnt *vt;      /* 0x08 */
    s32 end;       /* 0x0C: quadro em que acaba */
    s32 f10;       /* 0x10 */
    f32 f14;       /* 0x14 */
    s32 age;       /* 0x18: quadros desde o começo */
} Stance;

extern Obj *handle_target(Handle *h);

/* Contador global de quadros (membro de um objeto no C++). */
extern struct { s32 n; } D_003F736C;

extern s64 actor_get_flags(void *o);

static inline void destroy(Stance *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 Power_EffectStanceOfSteel_v2(Stance *self)
{
    self->age++;
    if (D_003F736C.n >= self->end || (actor_get_flags(handle_target(&self->target)) & 0x800000)) {
        destroy(self);
        return 0;
    }
    return 1;
}
