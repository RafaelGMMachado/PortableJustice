/* Registra no log o nome do objeto e o rotulo do valor; devolve 1. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct { s16 delta; s16 pad; const char *(*fn)(void *self); } FUN_001aa018_Slot;
typedef struct { u8 pad00[8]; FUN_001aa018_Slot slot8; } FUN_001aa018_Vtbl;
typedef struct { FUN_001aa018_Vtbl *vtbl; } FUN_001aa018_Self;
typedef struct { const char *name; } FUN_001aa018_Value;

extern const char D_003D4780[];
extern const char D_003D47B8[];
extern const char D_003D47E0[];
extern void debug_print(s32 type, const char *message, ...);

s32 FUN_001aa018(FUN_001aa018_Self *self, FUN_001aa018_Value **value)
{
    const char *fmt = D_003D4780;
    const char *name;
    const char *label;

    name = self->vtbl->slot8.fn((u8 *)self + self->vtbl->slot8.delta);
    if (*value != 0) {
        label = (*value)->name;
        if (label == 0)
            label = D_003D47B8;
    } else {
        label = D_003D47E0;
    }
    debug_print(0x20, fmt, name, *value, label);
    return 1;
}
