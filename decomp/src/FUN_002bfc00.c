#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct E { short delta; short index; s32 (*fn)(void); };
struct Obj { s32 a; s32 b; struct E *vt; };
struct Node { s32 a, b, c; struct Obj *obj; };
struct It { s32 a; struct Node *cur; s32 c[6]; };
#ifdef __mips__
extern void FUN_00174ce0(struct It *, void *, s32);
#else
extern void FUN_00174ce0(struct It *, void *, long long);
#endif
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, s32);
extern s32 lib_type_info_equal(s32, s32);

void *StandardEffects_v4(char *self, s32 arg)
{
    struct It it;
    struct Node *n;
    struct Obj *r = 0;

    FUN_00174ce0(&it, self + 4, 0);
    while ((n = it.cur) != 0) {
        if (n->obj && lib_type_info_equal(n->obj->vt->fn(), arg)) {
            r = n->obj;
            break;
        }
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
    return r;
}
