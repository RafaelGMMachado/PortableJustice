/* Grava um valor numa variável pública do script. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct FUN_0019e020_Obj;

struct FUN_0019e020_VEntry {
    s16 delta;
    s16 index;
    void *(*fn)();
};

struct FUN_0019e020_NameVTable {
    u8 pad00[0x30];
    struct FUN_0019e020_VEntry text;   /* 0x30 */
};

struct FUN_0019e020_Name {
    struct FUN_0019e020_NameVTable *vtbl;
};

struct FUN_0019e020_VTable {
    u8 pad00[0x38];
    struct FUN_0019e020_VEntry var;    /* 0x38 */
    u8 pad40[0x18];
    struct FUN_0019e020_VEntry name;   /* 0x58 */
};

struct FUN_0019e020_Self {
    u8 pad00[8];
    struct FUN_0019e020_VTable *vtbl;  /* 0x08 */
};

extern void debug_print(s32 type, const char *message, ...);
extern const char D_003D2D30[];

s32 ScriptFileHelper_v8(struct FUN_0019e020_Self *self, const char *var, s32 value)
{
    s32 *addr;
    struct FUN_0019e020_Name *n;
    const char *fmt;

    if (self->vtbl->var.fn((u8 *)self + self->vtbl->var.delta, var, &addr) == 0) {
    fmt = D_003D2D30;
    n = self->vtbl->name.fn((u8 *)self + self->vtbl->name.delta);
    debug_print(0x1000, fmt, n->vtbl->text.fn((u8 *)n + n->vtbl->text.delta), var);
 return 0;
 }
 *addr = value;
 return 1;
}
