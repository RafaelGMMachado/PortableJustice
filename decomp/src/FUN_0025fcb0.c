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
extern s32 FUN_00259098(void *, void *);
extern const char D_003E1E10[];
extern const char D_003F9248[];

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline const char *h_name(Handle *h)
{
    return h->p != 0 ? FUN_00393d48(h)->name : D_003F9248;
}

static inline void *h_id(Handle *h)
{
    return h->p;
}

/* Comando de script: testa a relação entre dois objetos e registra no log. */
s32 FUN_0025fcb0(void *amx, s32 *args)
{
    Handle h[2];
    s32 r = 0;

    h_init(&h[0], args[1]);
    h_init(&h[1], args[2]);
    if (h[0].p != 0 && h[1].p != 0) {
        r = FUN_00259098(h[0].p, h[1].p);
    }
    debug_print((s32)0x80000000, D_003E1E10, h_name(&h[0]), h_id(&h[0]), h_name(&h[1]), h_id(&h[1]), r);
    return r;
}
