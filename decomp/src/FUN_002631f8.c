#include "../include/common.h"

typedef struct Obj Obj;
/* Handle de objeto: so o ponteiro; o alinhamento o deixa na pilha desde a declaracao. */
typedef struct Handle { Obj *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *, s32);
extern char D_006C7400[];

typedef struct Bones { s32 v[3]; } Bones;

extern Bones D_003E2050;
extern void FUN_0012b3f8(Obj *, s32, f32, s32 *, s32, s32);
extern void FUN_00134b38(Obj *);
extern void FUN_00135668(Obj *);
extern void FUN_00135ee8(Obj *, s32);
extern void FUN_0013a160(Obj *);
extern void FUN_0013e688(Obj *);
extern void FUN_0011fe38(Obj *, s32);
extern void FUN_0013c8e8(Obj *);
extern void FUN_0013dcd8(Obj *);
extern void FUN_0013d720(Obj *);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* get() inline do handle: devolve o objeto nulo quando vazio. */
static inline Obj *h_get(Handle *h)
{
    if (h->p)
        return h->p;
    return (Obj *)D_006C7400;
}

/* Comando de script: liga no objeto o efeito de numero args[2] (nomes sao hipoteses). */
s32 FUN_002631f8(void *vm, s32 *args)
{
    Handle h;
    Obj *o;

    h_init(&h, args[1]);
    o = h_get(&h);
    if (o != 0) {
        Bones b = D_003E2050;

        switch (args[2]) {
        case 1:
            b.v[0] = 0;
            b.v[1] = 1;
            FUN_0012b3f8(o, 0, 144.0f, b.v, 0, 15);
            break;
        case 4:
            b.v[0] = 1;
            b.v[1] = 2;
            FUN_0012b3f8(o, 1, 144.0f, b.v, 30, 15);
            break;
        case 5:
            b.v[0] = 8;
            FUN_0012b3f8(o, 2, 100.0f, b.v, 0, 15);
            break;
        case 6:
            b.v[0] = 1;
            b.v[1] = 2;
            b.v[2] = 3;
            FUN_0012b3f8(o, 3, 60.0f, b.v, 0, 360);
            break;
        case 2:
            FUN_00134b38(o);
            break;
        case 3:
            FUN_00135668(o);
            break;
        case 7:
            FUN_00135ee8(o, 0);
            break;
        case 8:
            FUN_0013a160(o);
            break;
        case 9:
            FUN_0013e688(o);
            break;
        case 10:
            b.v[0] = 1;
            FUN_0012b3f8(o, 0, 144.0f, b.v, 0, 15);
            break;
        case 11:
            FUN_0011fe38(o, 0);
            break;
        case 12:
            FUN_0013c8e8(o);
            break;
        case 13:
            b.v[0] = 18;
            b.v[1] = 19;
            FUN_0012b3f8(o, 0, 144.0f, b.v, 0, 15);
            break;
        case 14:
            FUN_0013dcd8(o);
            break;
        case 15:
            FUN_0013d720(o);
            break;
        }
    }
    return 0;
}
