#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Obj {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    void *f28;
    u8 pad2C[0x2C];
    s64 flags;
    s8 count;
    u8 pad61[0x13];
    f32 f74;
    u8 pad78[4];
    f32 f7C;
    u8 pad80[0x18];
    void *f98;
    u8 pad9C[4];
    void *fA0;
} Obj;

extern f32 FUN_0019c268(f32);

s32 FUN_0033e9e8(Obj *o) {
    f32 rem;
    s32 n;
    s32 c;

    if ((o->flags & 0x60) && (o->f98 || o->fA0) && o->f7C > 0.0f) {
        if (o->f28) {
            rem = o->f7C - FUN_0019c268(o->f24 - o->f20);
            if (rem > 0.001f && rem > 0.0f) {
                n = EE_INT(EE_DIV(rem, FUN_0019c268(o->f74)) + 0.5f);
                c = __builtin_abs(o->count);
                if (c < n) {
                    o->count--;
                }
                if (c < n - 1) {
                    return 1;
                }
            }
        } else {
            o->count--;
            return 1;
        }
    }
    return 0;
}
