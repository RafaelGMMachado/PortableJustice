#include "../include/function_names.h"
#include "../include/common.h"

typedef struct O1df258 {
    char pad[0x114];
    f32 f114;
    f32 f118;
    f32 f11C;
    s32 mode;
} O1df258;

void StandardPlayerBot_v5(O1df258 *o, s32 m) {
    o->mode = m;
    switch (m) {
    case 0:
        o->f11C = o->f114 = 72.0f;
        o->f118 = 250.0f;
        break;
    case 1:
        o->f11C = o->f114 = 96.0f;
        o->f118 = 300.0f;
        break;
    case 2:
        o->f114 = 60.0f;
        o->f118 = 100.0f;
        o->f11C = 48.0f;
        break;
    }
}
