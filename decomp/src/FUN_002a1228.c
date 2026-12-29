#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;
typedef struct {
    u8 pad00[0x58];
    u64 flags;
} Obj;

extern Obj *handle_target(Handle *);
extern Handle D_006CA758[];

/* handle vazio devolve nulo; o jogo lê o campo mesmo assim */
static inline Obj *get(Handle *h) {
    if (h->p == 0) return 0;
    return handle_target(h);
}
s32 FUN_002a1228(s32 i) {
    Obj *o = get(&D_006CA758[i]);
    return (s32)(o->flags >> 1) & 1;
}
