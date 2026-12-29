#include "../include/function_names.h"
#include "../include/common.h"

/* SkillFlyingStrike: so o tamanho e conhecido aqui. */
typedef struct Skill { u8 raw[0x90]; } Skill;

extern s64 actor_get_flags(void *);
extern void *FUN_0017b380(s32);
extern Skill *SpellSGFlyingStrike_construct(void *, s32, s32, s32, void *, void *);

/* Cria a habilidade SkillFlyingStrike, se o personagem tiver a flag 0x100000. */
Skill *SkillSGFlyingStrike_v5(void *a, s32 b, void *hero, s32 d, s16 id)
{
    if (actor_get_flags(hero) & 0x100000)
        return SpellSGFlyingStrike_construct(FUN_0017b380(sizeof(Skill)), id, d, b, hero, a);
    return 0;
}
