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
/* Registro da tabela de heróis (0xB8 bytes). */
typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ u8 pad04[0x6C - 0x04];
    /* 0x6C */ char *name;
    /* 0x70 */ u8 pad70[0xB8 - 0x70];
} Hero;

extern Hero D_006C2D60[];
typedef struct { u8 pad000[0x368]; s32 hero; } Player;

extern s64 actor_get_flags(VObj *);
extern s32 FUN_0025fea0(u32);
/* __dynamic_cast do g++ 2.95 */
extern void *lib_dynamic_cast(void *(*)(), void (*)(void), s32, void *, void (*)(void), void *);
extern void Player_type(void);
extern void GameObject_type(void);
extern VObj D_006C7400;

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline VObj *h_obj(Handle *h)
{
    VObj *p = h->p;

    if (p != 0) {
        return p;
    }
    return &D_006C7400;
}

static inline Player *to_player(VObj *o)
{
    if (o == 0) {
        return 0;
    }
    return lib_dynamic_cast(o->vt[0].fn, Player_type, 1, VTHIS(o, 0), GameObject_type, o);
}

/* Comando de script: número do herói controlado, ou 15 se o objeto não é jogador. */
s32 FUN_0025ff48(void *amx, s32 *args)
{
    Handle h;
    s32 r = 15;

    h_init(&h, args[1]);
    if (h.p != 0) {
        if (actor_get_flags(FUN_00393d48(&h)) & 0x100000) {
            Player *p = to_player(h_obj(&h));

            r = FUN_0025fea0(D_006C2D60[p->hero].id);
        }
    }
    return r;
}
