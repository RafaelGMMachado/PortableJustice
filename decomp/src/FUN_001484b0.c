#include "../include/function_names.h"
typedef int s32;

typedef struct Entry {
    s32 a;
    s32 b;
    const char *name;
    s32 c;
} Entry;

asm(".extern D_003F7338, 4");
extern s32 D_003F7338;
extern Entry D_00561580[];
extern const char D_003CBB08[];
extern const char D_003F7340[];
extern void debug_print(s32 level, const char *fmt, ...);

void FUN_001484b0(void) {
    s32 i;

    debug_print(2, D_003CBB08);
    for (i = 0; i < D_003F7338; i++) {
        debug_print(2, D_003F7340, D_00561580[i].b, D_00561580[i].name);
    }
}
