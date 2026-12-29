#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *out, void *ctx, s32 id);
extern char *FUN_0019d240(Str *s);
extern char *FUN_0019d248(Str *s);
extern char *FUN_001889d8(void *o, char *name, s32 idx);

/* Comando de script: o ator tem a propriedade de nome args[2]? (nomes sao hipoteses) */
s32 FUN_00262ae8(void *ctx, s32 *args) {
    Handle h;
    Str key;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    FUN_0019d198(&key, ctx, args[2]);
    if (h.p != 0) {
        Obj *o = FUN_00393d48(&h);
        return FUN_001889d8(o, FUN_0019d240(&key), 0) != 0;
    }
    return 0;
}
