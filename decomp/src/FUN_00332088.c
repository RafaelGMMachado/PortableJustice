/* FUN_00332088: vai para o quadro com o rotulo dado; erro se nao existir. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x58];
    u16 frame;     /* 0x58 */
    u16 target;    /* 0x5A */
    char pad5C[4];
    s32 state;     /* 0x60 */
    char pad64[0xC];
    s64 status;    /* 0x70 */
} Movie;

extern char D_003ED978[];
extern u16 FUN_00335370(Movie *self, const char *label);
extern void FUN_00332028(Movie *self, u16 n);
extern s32 FUN_00332418(Movie *self, u16 frame, s32 run);
extern void debug_print(s32 level, const char *fmt, ...);

void FUN_00332088(Movie *self, const char *label)
{
    u16 n = FUN_00335370(self, label);

    if (n == 0xFFFF) {
        debug_print(0x40000, D_003ED978, label);
    } else {
        self->target = n;
        FUN_00332028(self, n);
        FUN_00332418(self, n, 1);
        self->frame = n;
        self->state = 0;
        self->status = 0;
    }
}
