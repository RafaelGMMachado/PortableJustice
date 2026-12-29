#include "../include/function_names.h"
#ifdef __mips__
extern void anim_advance(void *, float);

void FUN_00106c80(void *p)
{
    anim_advance(p, 1.0f);
}
#else
/* Quem chama passa mais três argumentos, que no console seguem nos registradores até a FUN_001072f8. */
extern short anim_advance(void *, float, void *, void *, void *);

void FUN_00106c80(void *p, void *pos, void *move, void *turn)
{
    anim_advance(p, 1.0f, pos, move, turn);
}
#endif
