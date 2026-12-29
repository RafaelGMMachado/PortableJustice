/* FUN_002e7ea0: metodo que entra no estado 4: ou troca a animacao (se o alvo esta caido)
 * ou alterna entre 3 variantes e emite um efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Target {
    char pad0[0x3DC];
    s32 f3DC;
} Target;

typedef struct Obj {
    char pad0[0x4AC];
    s32 state;
    s32 prevState;
    char pad4B4[8];
    s32 f4BC;
    char pad4C0[4];
    s32 variant;
} Obj;

extern char D_003E83F0[];

extern Target *FUN_002ca6c8(Obj *);
extern s64 actor_get_flags(void *);
extern s32 FUN_00188c60(Obj *);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_002cac98(Obj *);
extern void FUN_002cb3a8(Obj *, s32);
extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

static inline void set_state(Obj *self, s32 state) {
    self->f4BC = 0;
    self->prevState = self->state;
    self->state = state;
}

void FUN_002e7ea0(Obj *self) {
    Target *t;

    set_state(self, 4);
    t = FUN_002ca6c8(self);
    if ((actor_get_flags(t) & ((s64)0x8000 << 20)) && t->f3DC != 0) {
        FUN_002cae10(self, D_003E83F0);
        FUN_002cac98(self);
        return;
    }
    self->variant = (self->variant + (FUN_00188c60(self) & 1) + 1) % 3;
    FUN_002cb3a8(self, self->variant);
    FUN_00122e68(self, 0x32, 1, 0x12, 0x3E8, 0x32, 0, 0x65, 0.1f, 0.31f, 0.02f, 0x32);
}
