#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;
/* Objeto apontado pelos handles de D_006CA758 (nomes são hipóteses). */
typedef struct {
    u8 pad00[0x58];
    /* 0x58 */ u64 flags;
    /* 0x60 */ u64 state;
} Obj;

extern Obj *handle_target(Handle *);
extern Handle D_006CA758[];

/* handle vazio devolve nulo; o jogo lê o campo mesmo assim */
static inline Obj *get(Handle *h) {
    if (h->p == 0) return 0;
    return handle_target(h);
}

f32 FUN_002a0f68(s32 i) {
    Obj *o = get(&D_006CA758[i]);
    return (f32)((u32)(o->state >> 3) & 0xFFF) * (1.0f / 60.0f);
}
