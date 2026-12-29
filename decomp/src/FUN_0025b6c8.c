/* FUN_0025b6c8: comando de script: toca o recurso (grupo, nome) no componente 7; se não achar, registra o erro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char *p; } __attribute__((aligned(16))) Handle;
/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad04[0x28];
    char *name;     /* 0x2C */
} Obj;

typedef Obj *(*PFO)(void *);
typedef struct { char s[0x110]; } __attribute__((aligned(16))) Name;
typedef void (*PFS)(void *, void *, s32);
asm(".extern D_003F9208, 8");
extern char D_003F9208[8];
asm(".extern D_003F9210, 8");
extern char D_003F9210[8];

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern void *lump_get_entry(char *group, char *name, s32 warn);
extern char D_003E18F8[];
extern void FUN_0019d250(Name *n, char *suffix);
extern char *lib_strchr(char *s, s32 c);

static inline void name_make(Name *n, void *ctx, s32 id, char *suffix)
{
    char *dot;

    FUN_0019d198(n, ctx, id);
    dot = lib_strchr(n->s, 0x2E);
    if (dot != 0) {
        *dot = 0;
    }
    FUN_0019d250(n, suffix);
}

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

s32 FUN_0025b6c8(void *ctx, s32 *args)
{
    Handle h;
    Name group;
    Name name;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    name_make(&group, ctx, args[2], D_003F9208);
    name_make(&name, ctx, args[3], D_003F9210);
    if (h.p != 0) {
        if (lump_get_entry(FUN_0019d248(&group), FUN_0019d248(&name), 1) != 0) {
            Obj *o = vget(vget(FUN_00393d48(&h), 36), 7);
            VEnt *e = &o->vt[13];
            char *self = (char *)o + e->d;

            ((PFS)e->f)(self, lump_get_entry(FUN_0019d248(&group), FUN_0019d248(&name), 1), (u16)args[4]);
        } else {
            char *fmt = D_003E18F8;
            char *title = FUN_00393d48(&h)->name;

            debug_print(4, fmt, title, FUN_0019d240(&name));
        }
    }
    return 0;
}
