#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;
extern void FUN_00259790(void *o, u32 bone, V3 *pos, V3 *dir);
extern void FUN_001509a0(s32 kind, V3 *pos, V3 *dir);

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Comando de script: cria o efeito args[2] no osso args[3] do ator (nomes sao hipoteses). */
s32 FUN_00262b78(void *ctx, s32 *args) {
    Handle h;
    V3 pos;
    V3 dir;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        v3_zero(&pos);
        v3_zero(&dir);
        FUN_00259790(FUN_00393d48(&h), args[3], &pos, &dir);
        FUN_001509a0(args[2], &pos, &dir);
    }
    return 0;
}
