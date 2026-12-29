#include "../include/function_names.h"
typedef int s32;
typedef int s64 __attribute__((mode(DI)));
typedef struct Self { char pad[0x504]; s32 f504; s32 f508; char pad2[8]; s32 f514; } Self;
s64 actor_get_flags(Self *);
void FUN_00188fd0(Self *, s64);
void FUN_002ca978(Self *, s32);

static inline int maior(s32 a, s32 b) { return b < a; }

void FUN_002d6830(Self *self) {
    if (maior(self->f514, 0x78)) {
        FUN_00188fd0(self, actor_get_flags(self) & ((((s64)(s32)0xBFFFFFFF) << 9) | 0x1FF));
        FUN_002ca978(self, 3);
        self->f508 = self->f504;
        self->f504 = 0;
        self->f514 = 0;
    }
}
