#include "../include/function_names.h"
struct O { char *p; };
extern void PlayerStateKnockBack_v2(char *);

void PlayerBotStateKnockBack_v2(struct O *o)
{
    PlayerStateKnockBack_v2(o->p + 0x568);
}
