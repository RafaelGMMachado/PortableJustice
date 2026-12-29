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
typedef struct { void *p; u8 pad04[0x10 - 0x04]; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
/* Texto lido dos argumentos do script. */
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern s32 lib_strcasecmp(const char *, const char *);

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

/* Comando de script: o nome do objeto é igual ao texto? */
s32 FUN_0025fe10(void *amx, s32 *args)
{
    Handle h;
    Str s;

    h_init(&h, args[1]);
    FUN_0019d198(&s, amx, args[2]);
    if (h.p != 0) {
        const char *name = FUN_00393d48(&h)->name;

        if (name != 0) {
            return lib_strcasecmp(name, FUN_0019d248(&s)) == 0;
        }
    }
    return 0;
}
