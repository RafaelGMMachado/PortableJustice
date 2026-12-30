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

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void *FUN_001f4d80(Hero *, s32, s32, f32, f32, f32, s64, s32);
#else
extern void *FUN_001f4d80(Hero *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void list_free_all(Hit **);

/* SkillBlowBackBreath: procura um alvo a frente e solta o handle da busca. */
void *SkillBlowBackBreath_v7(void *self, Hero *o)
{
    s64 mask = ((s64)0xB002 << 22) | 0x200;
    void *r;

    FUN_00181bb8(&mask);
#ifdef __mips__
    r = FUN_001f4d80(o, o->angle, 1, 0.0f, 210.0f, 100.0f, (s64)0x8000 << 21, 0);
#else
    r = FUN_001f4d80(o, o->angle, 1, (s64)0x8000 << 21, 0, 0.0f, 210.0f, 100.0f);
#endif
    list_free_all(&o->target);
    FUN_00181bd0();
    return r;
}
