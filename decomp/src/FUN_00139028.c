#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VT1 { char p[0x150]; s16 adj; s16 pad; struct O2 *(*fn)(void *); };
struct O1 { struct VT1 *vt; };
struct VT2 { char p[0x70]; s16 adj; s16 pad; void (*fn)(void *, f32); };
struct O2 { struct VT2 *vt; };
typedef struct Obj { char p0[8]; void *vt; } Obj;

extern char D_003B2998[];
struct O1 *handle_target(void *);
void Effect_destroy(void *, s32);
void FUN_0017b3b0(void *);

void LoogieStuckOnYouEffect_destroy(char *arg0, s32 arg1) {
    struct O1 *a;
    struct O2 *b;

    ((Obj *)arg0)->vt = D_003B2998;
    a = handle_target(arg0 + 4);
    b = a->vt->fn((char *)a + a->vt->adj);
    b->vt->fn((char *)b + b->vt->adj, 1.0f);
    Effect_destroy(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}
