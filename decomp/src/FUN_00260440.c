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
extern s32 D_003FB96C;
extern s32 D_006C74B0[];
extern s32 FUN_0025a358(s32);
extern char *FUN_001889d8(VObj *, const char *, s32);
extern s32 FUN_00184030(char *, s32 *, s32);
extern const char D_003F9268[];

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: lista os objetos citados numa propriedade do objeto e devolve o primeiro. */
s32 FUN_00260440(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    D_003FB96C = 0;
    if (h.p != 0) {
        char *name = FUN_001889d8(FUN_00393d48(&h), D_003F9268, 0);

        if (name != 0) {
            FUN_00184030(name, D_006C74B0, 0x60);
            return FUN_0025a358(D_006C74B0[0]);
        }
    }
    return FUN_0025a358(0);
}
