#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

typedef struct { VEnt *vt; } VObj;

/* Valor construído por FUN_0019d000 e destruído por FUN_0019d090(v, 2). */
typedef struct {
    s32 x0;
    s32 x4;
    void *vt;
} Val;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; u8 pad04[0x10 - 0x04]; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
extern void ScriptFunction_construct_0019d000(Val *);
extern void ScriptFunction_destroy(Val *, s32);
extern s32 FUN_001399d8(VObj *, Val *);
extern s32 FUN_00139630(VObj *, Val *);
extern void debug_print(s32, const char *, ...);
extern const char D_003E1CA8[];

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline VObj *vget(VObj *o, s32 n)
{
    return o->vt[n].fn(VTHIS(o, n));
}

/* Comando de script: entrega um valor vazio ao canal args[2]. */
s32 FUN_0025e110(void *amx, s32 *args)
{
    Handle h;
    Val val;
    Val tmp;

    h_init(&h, args[1]);
    if (h.p != 0) {
        VObj *o;

        ScriptFunction_construct_0019d000(&val);
        o = vget(FUN_00393d48(&h), 40);
        switch (args[2]) {
        case 1:
            o->vt[3].fn(VTHIS(o, 3), &val);
            break;
        case 2:
            {
                VObj *a = FUN_00393d48(&h);

                ScriptFunction_construct_0019d000(&tmp);
                FUN_001399d8(a, &tmp);
                ScriptFunction_destroy(&tmp, 2);
            }
            break;
        case 3:
            o->vt[5].fn(VTHIS(o, 5), &val);
            break;
        case 4:
            {
                VObj *a = FUN_00393d48(&h);

                ScriptFunction_construct_0019d000(&tmp);
                FUN_00139630(a, &tmp);
                ScriptFunction_destroy(&tmp, 2);
            }
            break;
        case 5:
            o->vt[8].fn(VTHIS(o, 8), &val);
            break;
        case 6:
            o->vt[10].fn(VTHIS(o, 10), &val);
            break;
        }
        ScriptFunction_destroy(&val, 2);
    }
    debug_print((s32)0x80000000, D_003E1CA8, args[1], args[2]);
    return 0;
}
