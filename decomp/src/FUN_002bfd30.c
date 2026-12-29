#include "../include/function_names.h"
struct Node { int a, b, c; void *obj; };
struct It { int a; struct Node *cur; int c[6]; };
#ifdef __mips__
extern void FUN_00174ce0(struct It *, void *, int);
#else
extern void FUN_00174ce0(struct It *, void *, long long);
#endif
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

int StandardEffects_v6(char *self)
{
    struct It it;
    int count;

    FUN_00174ce0(&it, self + 4, 0);
    count = 0;
    while (it.cur) {
        count++;
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
    return count;
}
