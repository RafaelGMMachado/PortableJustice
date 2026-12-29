#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

typedef struct { u16 id; u16 count; } Item;

extern Item D_00575DD0[];
extern s32 D_003FAD8C;
extern char D_003D0030[], D_003D0048[], D_003D0070[], D_003D0088[], D_003D00A0[];
extern void debug_print(s32 level, const char *fmt, ...);

s32 FUN_001715b0(const char *name)
{
    s32 row;
    s32 i;

    if (D_003FAD8C == 32) {
        debug_print(0x40000, D_003D0030);
        return 0;
    }
    debug_print(1, D_003D0048, name, -1);
    {
        Str a, b;
        Obj *o = datamgr();
        struct VEnt *e = &o->vt[22];
        char *p = (char *)o + e->delta;

        string_key_make(&a, D_003D0070);
        string_key_make(&b, name);
        row = ((s32 (*)(void *, Str *, Str *))e->fn)(p, &a, &b);
    }
    if (row == -1)
        return 0;
    for (i = 0; i < D_003FAD8C; i++) {
        if (D_00575DD0[i].id == row)
            break;
    }
    if (i == D_003FAD8C) {
        if (D_00575DD0[i].count == 0xFF) {
            debug_print(0x40000, D_003D0088, name, row);
            return 0;
        }
        D_00575DD0[i].id = row;
        debug_print(0x40000, D_003D0048, name, row);
        D_003FAD8C++;
        if (D_003FAD8C == 32)
            debug_print(0x40000, D_003D00A0);
    }
    D_00575DD0[i].count++;
    return 1;
}
