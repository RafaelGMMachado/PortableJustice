/* FUN_002c7e50: comeca a acao e limpa o bit 39 das flags. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { u8 p0[0x4D4]; s32 a; s32 b; u8 p4DC[8]; s32 c; } Obj;

extern s32 FUN_002c7f68(Obj *, s32, s32);
extern s32 FUN_002c58a8(Obj *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

void FUN_002c7e50(Obj *self) {
    if (FUN_002c7f68(self, 2, 3)) {
        self->b = 1;
        self->a = 1;
        self->c = 1;
        FUN_002c58a8(self, 5);
        FUN_00188fd0(self, actor_get_flags(self) & ~((s64)1 << 39));
    }
}
