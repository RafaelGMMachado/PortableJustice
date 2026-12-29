#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pair { u16 a, b; } Pair;

extern char D_003F6E58[];
extern char D_003C9C18[];
extern char D_003C9C28[];
extern s32 FUN_001719b8(Pair *);
extern char *FUN_00171a88(s32);
extern s32 lib_strncmp(char *, char *, s32);
extern void debug_print(s32, char *, ...);
extern void FUN_001715b0(char *);

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

void FUN_00111260(s32 a0, s32 a1) {
    Pair arr[32];
    Pair *p;
    s32 n;
    s32 i;
    s32 sum;
    s32 lo;
    s32 x;
    s32 left;

    sum = 0;
    n = FUN_001719b8(arr);
    for (i = 0; i < n; i++) {
        if (lib_strncmp(FUN_00171a88(arr[i].a), D_003F6E58, 3) == 0) {
            {
                s32 t = arr[i].b;
                debug_print(0x40000, D_003C9C18, t);
                sum = t;
            }
            break;
        }
    }
    lo = 0;
    x = sum + a1 - 0xFF;
    left = a1 - *imax(&lo, &x);
    for (i = 0; i < left; i++) {
        FUN_001715b0(D_003C9C28);
    }
}
