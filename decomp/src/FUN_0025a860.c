/* FUN_0025a860: comando de script: muda as opções da parte 39 e solta uma peça para cada bit que deixou de aparecer. Nomes são hipóteses. */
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
typedef s32 (*PFI)(void *);
typedef s64 (*PFL)(void *);
typedef void (*PFS)(void *, s32);
asm(".extern D_003F9208, 8");
extern char D_003F9208[8];
asm(".extern D_003F9218, 8");
extern char D_003F9218[8];
asm(".extern D_003F9220, 8");
extern char D_003F9220[8];

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern void FUN_0025a3e8(Obj *o, char *group, char *mesh, char *tex, s64 mask, s32 flags);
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

static inline s32 clear(s64 m) { return !(m & 1); }
static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFI)e->f)((char *)o + e->d);
}

static inline s64 vmask(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFL)e->f)((char *)o + e->d);
}

s32 FUN_0025a860(void *ctx, s32 *args)
{
    Handle h;
    Name group;
    Name mesh;
    Name tex;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    name_make(&group, ctx, args[2], D_003F9208);
    name_make(&mesh, ctx, args[3], D_003F9220);
    name_make(&tex, ctx, args[4], D_003F9218);
    if (h.p != 0) {
        s64 old = vmask(vget(FUN_00393d48(&h), 39), 6);
        s64 gone;

        if (args[6] == 1) {
            Obj *o = vget(FUN_00393d48(&h), 39);
            VEnt *e = &o->vt[9];
            char *self = (char *)o + e->d;

            ((PFS)e->f)(self, vint(vget(FUN_00393d48(&h), 39), 8) | args[5]);
        } else {
            Obj *o = vget(FUN_00393d48(&h), 39);
            VEnt *e = &o->vt[9];
            char *self = (char *)o + e->d;

            ((PFS)e->f)(self, vint(vget(FUN_00393d48(&h), 39), 8) & ~args[5]);
        }
        gone = old & ~vmask(vget(FUN_00393d48(&h), 39), 6);
        if (gone != 0) {
            if (args[7] & 1) {
                FUN_0025a3e8(FUN_00393d48(&h), FUN_0019d240(&group), FUN_0019d240(&mesh), FUN_0019d240(&tex), gone,
                             args[7]);
            } else {
                s32 i = 0;

                do {
                    if (!clear(gone)) {
                        FUN_0025a3e8(FUN_00393d48(&h), FUN_0019d240(&group), FUN_0019d240(&mesh), FUN_0019d240(&tex),
                                     (s64)1 << i, args[7]);
                    }
                    gone >>= 1;
                    i++;
                } while (gone != 0);
            }
        }
    }
    return 0;
}
