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
extern const char D_003E1CE8[];
extern const char D_003E1D00[];
extern const char D_003E1D30[];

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

/* Comando de script: chama o método 4 do componente 37 com o alvo dele; devolve 1 se chamou. */
s32 FUN_0025f1d8(void *amx, s32 *args)
{
    Handle h;
    s32 r = 0;

    h_init(&h, args[1]);
    debug_print((s32)0x80000000, D_003E1CE8);
    if (h.p != 0) {
        Ref *ref = get_ref(vget(FUN_00393d48(&h), 37), 3);

        if (!get_s32(vget(FUN_00393d48(&h), 37), 7)) {
            VObj *o;
            VEnt *e;
            void *self;
            VObj *a;

            r = 1;
            debug_print((s32)0x80000000, D_003E1D00);
            o = vget(FUN_00393d48(&h), 37);
            e = &o->vt[4];
            self = (char *)o + e->delta;
            a = FUN_00393d48(&h);
            e->fn(self, a, handle_target(ref));
        } else {
            debug_print(4, D_003E1D30, FUN_00393d48(&h)->name);
        }
    }
    return r;
}
