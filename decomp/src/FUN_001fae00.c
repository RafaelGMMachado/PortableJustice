#include "../include/function_names.h"
#include "../include/common.h"

/* SkillColdBreath: so o tamanho e conhecido aqui. */
typedef struct Skill { u8 raw[0x88]; } Skill;

extern char D_003DAB58[];
extern void debug_print(s32, char *, ...);
extern s64 actor_get_flags(void *);
extern void *FUN_0017b380(s32);
extern Skill *SpellBlowBackBreath_construct(void *, s32, s32, s32, void *, void *);

/* Cria a habilidade SkillColdBreath, se o personagem tiver a flag 0x100000. */
Skill *SkillBlowBackBreath_v5(void *a, s32 b, void *hero, s32 d, s16 id)
{
    debug_print(0x800000, D_003DAB58);
    if (actor_get_flags(hero) & 0x100000)
        return SpellBlowBackBreath_construct(FUN_0017b380(sizeof(Skill)), id, d, b, hero, a);
    return 0;
}
