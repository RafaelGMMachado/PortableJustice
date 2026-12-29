#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7B2C, 4");

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Obj3f7540 {
    VEnt *vtable;
} Obj3f7540;

extern s32 D_003F7B2C;
extern Obj3f7540 *D_003F7540;
extern char D_003D02B8[];
extern const char D_003F7B30[];
extern const char D_003F7B38[];
extern const char D_003F7B40[];
extern const char D_003F7B48[];
extern const char D_003F7B50[];
extern const char D_003F7B58[];
extern const char D_003F7B60[];
extern const char D_003F7B68[];
extern const char D_003F7B70[];
extern const char D_003F7B78[];
extern const char D_003F7B80[];

extern char *lib_strrchr(const char *, s32);
extern s32 lib_strcmp(const char *, const char *);
extern void FUN_001065b8(void *);
extern s32 FUN_0017d680(const char *, void *);
extern void debug_print(s32, const char *, ...);
extern s32 sprite_relocate_block(void *);
extern void FUN_0014d3c0(void *);
extern s32 FUN_001b43b8(void *, s32);
extern void FUN_001a31b8(const char *, void *, s32, s32);
extern void FUN_001ae990(void *);
extern void gads_manager_create(void);
extern void FUN_0032f908(const char *, void *);

s32 FUN_001752c0(const char *name, void *data, s32 size) {
    s32 ret = 0;
    char *dot = lib_strrchr(name, '.');
    char *ext;
    s32 n;

    if (dot == 0) {
        return 0;
    }
    ext = dot + 1;
    if (lib_strcmp(ext, D_003F7B30) == 0) {
        FUN_001065b8(data);
    } else if (lib_strcmp(ext, D_003F7B38) == 0) {
        n = FUN_0017d680(name, data);
        ret = 0;
        if (n != 0) {
            ret = size - n;
        }
    } else if (lib_strcmp(ext, D_003F7B40) == 0) {
        debug_print(0x100000, D_003D02B8, name);
        n = sprite_relocate_block(data);
        ret = 0;
        if (n != 0) {
            ret = size - n;
        }
    } else if (lib_strcmp(ext, D_003F7B48) == 0) {
        FUN_0014d3c0(data);
    } else if (lib_strcmp(ext, D_003F7B50) == 0) {
        n = FUN_001b43b8(data, size);
        ret = 0;
        if (n != 0) {
            ret = size - n;
        }
    } else if (lib_strcmp(ext, D_003F7B58) == 0) {
        FUN_001a31b8(name, data, D_003F7B2C, size);
        ret = size - 0x40;
    } else if (lib_strcmp(ext, D_003F7B60) == 0) {
        FUN_001ae990(data);
    } else if (lib_strcmp(ext, D_003F7B68) == 0) {
        /* nada a carregar */
    } else if (lib_strcmp(ext, D_003F7B70) == 0) {
        Obj3f7540 *o;
        VEnt *e;
        s32 used;

        if (D_003F7540 == 0) {
            gads_manager_create();
        }
        o = D_003F7540;
        e = &o->vtable[1];
        used = ((s32 (*)(void *, const char *, void *, s32)) e->fn)((char *) o + e->delta, name, data, size);
        if (used != 0 && used < size) {
            ret = size;
            ret -= used;
        }
    } else if (lib_strcmp(ext, D_003F7B78) == 0) {
        FUN_0032f908(name, data);
        ret = size;
    } else {
        lib_strcmp(ext, D_003F7B80);
    }
    return ret;
}
