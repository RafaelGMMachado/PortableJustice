#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x38];
    s32 f38;
    char pad3C[0x16];
    u16 h52;
} Obj329D38;

void FMorph_v16(Obj329D38 *self) {
    if (self->h52 != 0) {
        self->f38 = 1;
    }
}
