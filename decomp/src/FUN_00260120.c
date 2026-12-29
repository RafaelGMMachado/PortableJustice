#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ const char *name;
} VObj;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
extern void debug_print(s32, const char *, ...);
extern f64 lib_fptodp(f32); /* float -> double */
extern const char D_003E1E80[];

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 id;
    /* 0x08 */ f32 value;
} Args;

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: passa um float ao método 16 do objeto e registra no log. */
s32 FUN_00260120(void *amx, Args *args)
{
    Handle h;

    h_init(&h, args->id);
    debug_print((s32)0x80000000, D_003E1E80, lib_fptodp(args->value));
    if (h.p != 0) {
        VObj *o = FUN_00393d48(&h);

        ((void (*)(void *, f32))o->vt[16].fn)(VTHIS(o, 16), args->value);
    }
    return 0;
}
