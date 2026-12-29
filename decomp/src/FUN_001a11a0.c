#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Snd {
    s8 name[0x3C];
    s32 bytes;
    s32 rate;
    s32 a5;
    s16 a6;
    s32 a7;
} Snd;

extern char D_003D30E8[];
extern Snd *FUN_001a3508(void);
extern char *FUN_001a34c8(void);
extern void debug_print(s32, const char *, ...);
extern void FUN_001a1668(s32, char *, s32, s32, s32, s32, s32, s32);

void FUN_001a11a0(s32 n, s32 idx, s32 id) {
    Snd *tab = FUN_001a3508();
    Snd *e;
    s32 i;

    if (tab) {
        for (i = 0; i <= idx; i++) {
            if (!tab[i].name[0]) {
                return;
            }
        }
        e = &tab[idx];
        debug_print(8, D_003D30E8, e, e->bytes >> 10, e->rate >> 10);
        FUN_001a1668(n, FUN_001a34c8(), id, e->rate, e->bytes, e->a5, e->a6, e->a7);
    }
}
