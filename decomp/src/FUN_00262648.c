#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

static inline void handle_open(Handle *h, s32 id) {
    h->p = 0;
    FUN_00393d30(h, id);
}
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);

/* Comando de script: devolve o time do ator (1, 2, 3 ou 0; nomes sao hipoteses). */
s32 FUN_00262648(void *ctx, s32 *args) {
    Handle h;
    s64 flags;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        flags = actor_get_flags(FUN_00393d48(&h));
        if (flags & ((s64)0x8000 << 20)) return 1;
        if (flags & ((s64)0x8000 << 21)) return 2;
        if (flags & ((s64)0x8000 << 19)) return 3;
    }
    return 0;
}
