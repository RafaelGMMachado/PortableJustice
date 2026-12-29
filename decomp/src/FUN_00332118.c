#include "../include/function_names.h"
typedef unsigned short u16; typedef int s32;
typedef int s64 __attribute__((mode(DI)));
typedef struct Movie {
    char pad0[0x5A]; u16 target; char pad5C[4]; s32 state; char pad64[0xC]; s64 status;
    char pad78[0xB0 - 0x78]; s32 fB0;
} Movie;
extern char D_003ED978[];
extern u16 FUN_00335370(Movie *, const char *);
extern void FUN_00332028(Movie *, u16);
extern void debug_print(s32, const char *, ...);

void FUN_00332118(Movie *self, const char *label)
{
    u16 n = FUN_00335370(self, label);

    if (n == 0xFFFF) {
        debug_print(0x40000, D_003ED978, label);
    } else {
        self->target = n;
        FUN_00332028(self, n);
        self->fB0 = 0;
        self->state = 1;
        self->status |= 3;
    }
}
