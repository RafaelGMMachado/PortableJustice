#include "../include/function_names.h"
asm(".extern D_003F9208, 8");
asm(".extern D_003F9230, 8");
#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro; o alinhamento o deixa na pilha desde a declaracao. */
typedef struct Handle { Obj *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);

typedef struct Name { char s[0x110]; } __attribute__((aligned(16))) Name;

extern char D_003F9208[8];
extern char D_003F9230[8];
extern void FUN_0019d198(Name *, void *, s32);
extern char *FUN_0019d248(Name *);
extern void FUN_0019d250(Name *, char *);
extern char *lib_strchr(char *, s32);
extern void FUN_0013f850(Obj *, char *, char *, s32);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Le um nome do script e troca a extensao. */
static inline void name_make(Name *n, void *vm, s32 id, char *ext)
{
    char *dot;

    FUN_0019d198(n, vm, id);
    dot = lib_strchr(n->s, '.');
    if (dot != 0)
        *dot = 0;
    FUN_0019d250(n, ext);
}

/* Comando de script: dois nomes de arquivo para o objeto args[1]; args[2] escolhe o modo. */
s32 FUN_002638e8(void *vm, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    if (h.p != 0) {
        Name group;

        switch (args[2]) {
        case 1: {
            Name name;
            Obj *o;
            char *g;

            name_make(&group, vm, args[3], D_003F9208);
            name_make(&name, vm, args[4], D_003F9230);
            o = FUN_00393d48(&h);
            g = FUN_0019d248(&group);
            FUN_0013f850(o, g, FUN_0019d248(&name), 0);
            break;
        }
        case 2: {
            Name name;
            Obj *o;
            char *g;

            name_make(&group, vm, args[3], D_003F9208);
            name_make(&name, vm, args[4], D_003F9230);
            o = FUN_00393d48(&h);
            g = FUN_0019d248(&group);
            FUN_0013f850(o, g, FUN_0019d248(&name), 1);
            break;
        }
        }
    }
    return 0;
}
