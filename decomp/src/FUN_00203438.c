#include "../include/function_names.h"
extern int Power_EffectStanceOfSteel_type(void);

int SkillStanceOfSteel_v9(int a, int o)
{
    int t = *(int *)o;
    int delta = *(short *)(t + 0x150);
    int r, e, x;
    t = *(int *)(t + 0x154);
    r = ((int (*)())t)(o + delta);
    e = *(int *)r + 0x20;
    r += *(short *)e;
    x = Power_EffectStanceOfSteel_type();
    return (*(int (**)(int, int))(e + 4))(r, x) != 0;
}
