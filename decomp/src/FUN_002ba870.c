#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VT2ba870 {
    char pad0[8];
    s16 delta;
    s16 pad0A;
    void *(*fn)(void *);
} VT2ba870;

typedef struct Ent2ba870 {
    char pad0[4];
    s32 count;
    char pad8[0xC];
    char *items;
} Ent2ba870;

typedef struct O2ba870 {
    char pad0[4];
    s32 h4;
    char pad8[0xC];
    s32 f14;
    u8 f18;
    char pad19[7];
    s32 f20;
} O2ba870;

extern s32 FUN_00166820(s32);
extern Ent2ba870 *FUN_00167240(s32);
extern VT2ba870 **handle_target(void *);

void *StandardTarget_v8(O2ba870 *o) {
    if (o->f14 != 0) {
        if (o->f18 == 0x40) {
            s32 a = o->f20;
            if (a != 0) {
                Ent2ba870 *e = FUN_00167240(FUN_00166820(a));
                if (e != 0) {
                    return e->items + ((e->count - 1) << 6);
                }
            }
        }
        return (char *)o + 8;
    } else {
        void *obj = handle_target(&o->h4);
        VT2ba870 *vt = *(VT2ba870 **)obj;
        return vt->fn((char *)obj + vt->delta);
    }
}
