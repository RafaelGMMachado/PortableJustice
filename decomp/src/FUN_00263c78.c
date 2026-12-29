#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct Obj {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ char *name;
} Obj;

/* Handle de objeto: so o ponteiro; o alinhamento o deixa na pilha desde a declaracao. */
typedef struct Handle { Obj *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *, s32);
extern Obj *FUN_00393d48(Handle *);

typedef struct Name { char s[0x110]; } __attribute__((aligned(16))) Name;
typedef struct V3 { f32 x, y, z; } V3;

extern Obj *D_003F81D0;
extern char D_003E2108[];
extern char D_003E2130[];
extern char D_003F9270[];
extern char D_003F9278[];
extern char D_003F9280[];
extern void FUN_0019d198(Name *, void *, s32);
extern char *FUN_0019d248(Name *);
extern s32 lib_strcasecmp(char *, char *);
extern void string_manager_create(void);
extern void FUN_001846f0(void *, V3 *, s32, s32);
extern void debug_print(s32, char *, ...);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *mgr(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

/* Procura um recurso pelo nome no gerente. */
static inline void *res_find(char *name)
{
    void *r = 0;
    Obj *m = mgr();
    VEnt *e = &m->vt[1];
    void **p = (void **)e->fn((char *)m + e->delta, name);

    if (p != 0)
        r = *p;
    return r;
}

static inline V3 *obj_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return (V3 *)e->fn((char *)o + e->delta);
}

/* Comando de script: troca o objeto args[1] pelo recurso de nome args[2] e registra o resultado. */
s32 FUN_00263c78(void *vm, s32 *args)
{
    Handle h;
    Name name;
    s32 ok = 0;
    s32 same = 0;

    h_init(&h, args[1]);
    FUN_0019d198(&name, vm, args[2]);
    if (h.p != 0) {
        char *cur = FUN_00393d48(&h)->name;

        if (lib_strcasecmp(cur, FUN_0019d248(&name)) != 0) {
            void *r = res_find(FUN_0019d248(&name));

            if (r != 0) {
                V3 pos;

                ok = 1;
                pos = *obj_pos(FUN_00393d48(&h));
                FUN_001846f0(r, &pos, 0, 0);
            }
        } else {
            same = 1;
        }
    }
    debug_print(0x80000000, D_003E2108, args[1], FUN_0019d248(&name),
                 ok ? D_003F9270 : D_003F9278, same ? D_003E2130 : D_003F9280);
    return 0;
}
