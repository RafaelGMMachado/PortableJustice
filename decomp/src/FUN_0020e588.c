/* SkillTakeDown: fábrica do SpellTakeDown (0x48 bytes); só cria se o dono não tem o campo +0x3DC ligado.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
typedef struct V3 { float x, y, z; } V3;

typedef struct Owner {
    char p000[0x3DC];
    int x3DC;               /* 0x3DC */
} Owner;

extern void *FUN_0017b380(int);
extern void *SpellTakeDown_construct(void *, short, V3 *, int, Owner *, void *);

void *SkillTakeDown_v5(void *sheet, int b, Owner *owner, V3 *pos, short yaw)
{
    void *p;

    if (!owner->x3DC)
        p = SpellTakeDown_construct(FUN_0017b380(0x48), yaw, pos, b, owner, sheet);
    else
        p = 0;
    return p;
}
