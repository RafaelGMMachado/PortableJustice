/* Pega a superfície de água usada há mais tempo (fim da lista), solta o dono antigo e a põe no começo. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Dono { s32 pad[2]; s32 agua; } Dono;
typedef struct Ref { Dono *d; } Ref;
typedef struct Water {
    u8 pad0[0x1290];
    s32 id;                 /* 0x1290 */
    s32 time;               /* 0x1294 */
    struct Water *next;     /* 0x1298 */
    struct Water *prev;     /* 0x129C */
    Ref *ref;               /* 0x12A0 */
} Water;

extern struct { Water *w; } D_003FB16C;
extern Water *D_003FB170;
extern struct { s32 t; } D_003F736C;

Water *FUN_001b8e80(s32 id, Ref *ref)
{
    Water *w = D_003FB170;

    D_003FB170 = w->prev;
    D_003FB170->next = 0;
    if (w->ref)
        w->ref->d->agua = 0;
    w->ref = ref;
    w->next = D_003FB16C.w;
    D_003FB16C.w->prev = w;
    D_003FB16C.w = w;
    w->prev = 0;
    w->time = D_003F736C.t;
    w->id = id;
    return w;
}
