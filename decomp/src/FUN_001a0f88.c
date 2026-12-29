#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry1a0f88 {
    char name[0x4A];
    s16 unk4A;
    char pad4C[4];
} Entry1a0f88;

extern s32 D_003F7380;
extern char D_003D30B8[];
extern Entry1a0f88 *FUN_001a3508(void);
extern s32 lib_strcmp(const char *, const char *);
extern void debug_print(s32, const char *, ...);

Entry1a0f88 *FUN_001a0f88(const char *name) {
    Entry1a0f88 *t = FUN_001a3508();
    s32 exact;
    s32 any;
    s32 i;

    if (t == 0) {
        return 0;
    }
    exact = -1;
    any = -1;
    for (i = 0; t[i].name[0] != 0; i++) {
        Entry1a0f88 *e = &t[i];
        if (lib_strcmp(name, e->name) == 0) {
            s32 v = e->unk4A;
            if (v == 0) {
                any = i;
            }
            if (v == D_003F7380) {
                exact = i;
            }
        }
    }
    if (exact < 0 && any < 0) {
        debug_print(8, D_003D30B8, name);
        return 0;
    }
    if (!(exact > -1)) {
        exact = any;
    }
    return &t[exact];
}
