#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void handle_set(Handle *h, void *o);
extern void list_free_all(Handle *h);
extern void FUN_002e7be0(void *mgr);
extern void *D_003F9AA0;

static inline void handle_init(Handle *h, void *o) {
    h->p = 0;
    handle_set(h, o);
}

/* Comando de script: evento args[2] do chefe (so o 1 faz algo; nomes sao hipoteses). */
s32 FUN_002630a0(void *ctx, s32 *args) {
    Handle h;
    Handle who;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        handle_init(&who, h.p);
        switch (args[2]) {
        case 0:
            break;
        case 1:
            FUN_002e7be0(D_003F9AA0);
            break;
        }
        list_free_all(&who);
    }
    return 0;
}
