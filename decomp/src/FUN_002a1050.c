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

static inline s8 clamp(s8 v, s32 lo, s32 hi) {
    return v > hi ? hi : (v < lo ? lo : v);
}

void FUN_002a1050(s32 i, s8 v) {
    Obj *o = get(&D_006CA758[i]);
    s8 n;
    { s32 hi = 7; if (v <= hi) n = v < 0 ? 0 : v; else n = 7; }
    o->flags = (o->flags & ~(s64)0x38) | ((u64)(n & 7) << 3);
}
