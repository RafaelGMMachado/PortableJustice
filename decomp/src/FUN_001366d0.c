/* g++ 2.95 constructor shape with two inline three-word clears (hypothesis). */
#include "../include/function_names.h"
extern char D_003B3028[];
extern void Effect_construct(char *, char *);
struct V3 { int x, y, z; };
static inline void clear(struct V3 *v) { v->x = 0; v->y = 0; v->z = 0; }

char *EffectFlyingInertia_construct(char *self, char *actor)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B3028;
    clear((struct V3 *)(self + 0xC));
    clear((struct V3 *)(self + 0x18));
    return self;
}
