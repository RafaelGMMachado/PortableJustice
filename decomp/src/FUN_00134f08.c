/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B3478[];
extern void Effect_construct(char *, char *);
extern void handle_set(void *, int);

char *EffectBrainiacSpiderMines_construct(char *self, char *actor, int kind, int ref)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B3478;
    *(char *)(self + 0xC) = kind;
    *(int *)(self + 0x10) = 0;
    handle_set(self + 0x10, ref);
    return self;
}
