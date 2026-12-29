#include "../include/function_names.h"
#include "../include/common.h"

/* SkillStanceOfSteel: so o tamanho e conhecido aqui. */
typedef struct Skill { u8 raw[0x40]; } Skill;

extern char D_003DB6A8[];
extern void debug_print(s32, char *, ...);
extern void *FUN_0017b380(s32);
extern Skill *SpellStanceOfSteel_construct(void *, s32, s32, s32, void *, void *);

/* Cria a habilidade SkillStanceOfSteel. */
Skill *SkillStanceOfSteel_v5(void *a, s32 b, void *hero, s32 d, s16 id)
{
    debug_print(0x800000, D_003DB6A8);
    return SpellStanceOfSteel_construct(FUN_0017b380(sizeof(Skill)), id, d, b, hero, a);
}
