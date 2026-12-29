#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;
/* Objeto apontado pelos handles de D_006CA758 (nomes são hipóteses). */
typedef struct {
    u8 pad00[0x58];
    /* 0x58 */ u64 flags;
    /* 0x60 */ u64 state;
} Obj;

extern u32 lib_fixunssfsi(f32);
extern Obj *handle_target(Handle *);
extern Handle D_006CA758[];

/* handle vazio devolve nulo; o jogo lê o campo mesmo assim */
static inline Obj *get(Handle *h) {
    if (h->p == 0) return 0;
    return handle_target(h);
}

static inline f32 fclamp(f32 v, f32 lo, f32 hi) {
    return v > hi ? hi : (v < lo ? lo : v);
}

void FUN_002a1170(s32 i, f32 sec) {
    Obj *o = get(&D_006CA758[i]);
    u32 n = lib_fixunssfsi(fclamp(sec, 0.0f, 60.0f) * 60.0f);
    o->flags = (o->flags & ~(s64)0x3FFC0) | ((u64)(n & 0xFFF) << 6);
}
