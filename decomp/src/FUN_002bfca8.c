#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Node { int a, b, c; int val; };
struct It { int a; struct Node *cur; int c[6]; };
#ifdef __mips__
extern void FUN_00174ce0(struct It *, void *, int);
#else
extern void FUN_00174ce0(struct It *, void *, long long);
#endif
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

s32 StandardEffects_v5(char *self, s32 idx) {
    struct It it;
    struct Node *n;
    s32 i = 0;
    s32 r;

    FUN_00174ce0(&it, self + 4, 0);
    for (n = it.cur; n; n = it.cur) {
        if (i == idx) {
            r = n->val;
            FUN_00174d78(&it, 2);
            return r;
        }
        i++;
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
    return 0;
}
