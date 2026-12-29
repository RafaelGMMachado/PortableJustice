/* SkillWhirlwind: o poder só vale para um alvo sem o bit 38 dos estados; sem alvo, responde pelo campo
 * +0x370 da própria habilidade. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Skill {
    char p000[0x370];
    s32 x370;               /* 0x370 */
} Skill;

extern s64 actor_get_flags(void *);

s32 SkillWhirlwind_v8(Skill *self, void *target)
{
    if (target) {
        if (actor_get_flags(target) & ((s64)0x8000 << 23))
            return 0;
    } else {
        return self->x370 != 0;
    }
    return 1;
}
