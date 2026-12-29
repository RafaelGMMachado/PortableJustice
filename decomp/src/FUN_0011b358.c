/* Base constructor (hypothesis). */
#include "../include/function_names.h"
extern char D_003B5720[];
extern char D_003FAA40[4];
extern void handle_set(char *, char *);
extern void FUN_0011b2e0(void);
extern void FUN_00174bc8(char *, char *, char *);

char *Effect_construct(char *self, char *actor)
{
    *(int *)self = 0;
    *(int *)(self + 4) = 0;
    *(char **)(self + 8) = D_003B5720;
    handle_set(self + 4, actor);
    FUN_0011b2e0();
    FUN_00174bc8(D_003FAA40, self, self);
    return self;
}
