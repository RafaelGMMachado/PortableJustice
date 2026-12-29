#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Ent {
    char pad[0x70];
    char *name;
} Ent;

extern s32 D_003F98E0;
asm(".extern D_003F98E0, 4");
extern void *D_006CA758[];
extern Ent *handle_target(void **h);
extern s32 lib_strcasecmp(char *a, char *b);

Ent *FUN_002a1468(char *name, s32 *outIdx) {
    s32 i = 0;
    Ent *found = 0;

    for (; i < D_003F98E0; i++) {
        Ent *e = 0;

        if (D_006CA758[i] != 0)
            e = handle_target(&D_006CA758[i]);
        if (lib_strcasecmp(name, e->name) == 0) {
            found = e;
            if (outIdx != 0)
                *outIdx = i;
            break;
        }
    }
    return found;
}
