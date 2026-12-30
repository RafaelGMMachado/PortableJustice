#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Resultado da busca: o objeto achado fica em +0xC. */
typedef struct Hit {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ void *obj;
} Hit;

/* Personagem dono da habilidade. */
typedef struct Hero {
    /* 0x000 */ VEnt *vt;
    /* 0x004 */ u8 pad004[0x1B4 - 0x004];
    /* 0x1B4 */ Hit *target;
    /* 0x1B8 */ u8 pad1B8[0x3DC - 0x1B8];
    /* 0x3DC */ s32 angle;
} Hero;

#ifdef __mips__
extern void FUN_001c9ed0(Hero *, f32, s32, f32, f32, s64, s32);
#else
extern void FUN_001c9ed0(Hero *, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void list_free_all(Hit **);

/* Metodo virtual 5: raio do personagem (hipotese). */
static inline f32 hero_radius(Hero *o)
{
    VEnt *e = &o->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

/* SkillSuperPunch: procura um alvo perto e devolve o objeto achado (ou 0). */
void *SkillSGSuperPunch_v7(void *self, Hero *o)
{
    void *r = 0;
    f32 near = hero_radius(o);

#ifdef __mips__
    FUN_001c9ed0(o, near, o->angle, hero_radius(o) * 4.0f, 180.0f, (s64)0x9000 << 21, 0);
#else
    FUN_001c9ed0(o, o->angle, (s64)0x9000 << 21, 0, near, hero_radius(o) * 4.0f, 180.0f);
#endif
    if (o->target != 0)
        r = o->target->obj;
    list_free_all(&o->target);
    return r;
}
