#include "../include/function_names.h"
#include "../include/common.h"

/* Descarta um recurso do pacote conforme a extensao do nome (par de FUN_001752c0). Nomes sao hipoteses. */
typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Obj3f7540 {
    VEnt *vtable;
} Obj3f7540;

extern Obj3f7540 *D_003F7540;
extern char D_003D0318[];
extern const char D_003F7B40[];
extern const char D_003F7B48[];
extern const char D_003F7B50[];
extern const char D_003F7B58[];
extern const char D_003F7B60[];
extern const char D_003F7B70[];
extern const char D_003F7B78[];
extern const char D_003F7BB0[];

extern char *lib_strrchr(const char *, s32);
extern s32 lib_strcmp(const char *, const char *);
extern void debug_print(s32, const char *, ...);
extern void FUN_001b3560(void *);
extern void FUN_001b4de0(void *);
extern void FUN_001ae898(void *);
extern void FUN_0014d400(void *);
extern void FUN_001a30b8(void *);
extern void gads_manager_create(void);

static inline Obj3f7540 *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void unload(Obj3f7540 *o, const char *name, void *data, s32 size)
{
    VEnt *e = &o->vtable[2];

    ((void (*)(void *, const char *, void *, s32)) e->fn)((char *) o + e->delta, name, data, size);
}

void FUN_00175880(const char *name, void *data, s32 size)
{
    char *ext = lib_strrchr(name, '.');

    if (ext == 0)
        return;
    debug_print(2, D_003D0318, name);
    ext++;
    if (lib_strcmp(ext, D_003F7B40) == 0) {
        FUN_001b3560(data);
    } else if (lib_strcmp(ext, D_003F7B50) == 0) {
        FUN_001b4de0(data);
    } else if (lib_strcmp(ext, D_003F7B60) == 0) {
        FUN_001ae898(data);
    } else if (lib_strcmp(ext, D_003F7B48) == 0) {
        FUN_0014d400(data);
    } else if (lib_strcmp(ext, D_003F7B58) == 0 || lib_strcmp(ext, D_003F7BB0) == 0) {
        FUN_001a30b8(data);
    } else if (lib_strcmp(ext, D_003F7B70) == 0) {
        unload(datamgr(), name, data, size);
    } else {
        lib_strcmp(ext, D_003F7B78);
    }
}
