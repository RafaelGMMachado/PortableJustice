/* SkillLeapingFuryKick: recusa um alvo com o bit 20 dos estados e o campo +0x3DC ligados; nos outros
 * casos vale a resposta da classe base. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Actor {
    char p000[0x3DC];
    s32 x3DC;               /* 0x3DC */
} Actor;

extern s64 actor_get_flags(void *);
extern s32 Skill_v3(void *, Actor *, s32);

s32 SkillLeapingFuryKick_v3(void *self, Actor *target, s32 arg)
{
    if ((actor_get_flags(target) & 0x100000) && target->x3DC)
        return 0;
    return Skill_v3(self, target, arg);
}
