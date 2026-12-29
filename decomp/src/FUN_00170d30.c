#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VT { char p[8]; s16 adj; s16 pad; void (*fn)(void *, s32); };
struct Ent { s32 a; struct Ent2 *e; };
struct Ent2 { char p[0x64C]; struct VT *vt; };
struct Ent *FUN_00386628(void *, s32);
void FUN_00386768(void *, s32);
void debug_print(s32, void *, ...);
extern char D_003CFE20[];

void FUN_00170d30(s32 *arg0) {
    s32 n;
    s32 i;
    struct Ent2 *e;

    n = arg0[1];
    i = n;
    while (i > 0) {
        i--;
        e = FUN_00386628(arg0, i)->e;
        if (e != 0) {
            e->vt->fn((char *)e + e->vt->adj, 3);
        }
        FUN_00386768(arg0, i);
    }
    debug_print(0x800000, D_003CFE20, n);
}
