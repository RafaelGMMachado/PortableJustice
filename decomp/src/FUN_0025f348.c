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
/* Referência contada: o alvo é válido se obj != 0. */
typedef struct { u8 pad00[0xC]; void *obj; } RefBody;
typedef struct { RefBody *p; } Ref;

extern VObj *handle_target(Ref *);
extern void debug_print(s32, const char *, ...);
extern char *FUN_00253db8(VObj *);
extern const char D_003E1D88[];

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

static inline s32 get_s32(VObj *o, s32 n)
{
    return ((s32 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline Ref *get_ref(VObj *o, s32 n)
{
    return ((Ref *(*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline s32 ref_ok(Ref *r)
{
    s32 ok = 0;

    if (r->p != 0) {
        ok = r->p->obj != 0;
    }
    return ok;
}

/* Comando de script: devolve o alvo do componente 37 (0 se não há). */
char *FUN_0025f348(void *amx, s32 *args)
{
    Handle h;
    char *r = 0;

    h_init(&h, args[1]);
    if (h.p != 0 && ref_ok(get_ref(vget(FUN_00393d48(&h), 37), 3)) && get_s32(vget(FUN_00393d48(&h), 37), 7)) {
        r = FUN_00253db8(handle_target(get_ref(vget(FUN_00393d48(&h), 37), 3)));
    }
    debug_print((s32)0x80000000, D_003E1D88, r);
    return r;
}
