/* Verdadeiro se a linha i da tabela do item tem algum bit num dos dois campos de 64 bits. */
#include "../include/common.h"

typedef struct { s64 set, clear; } Entry;
/* Tabela como struct de vetor: o endereço da linha é refeito a cada campo, como no original. */
typedef struct { Entry v[64]; } Tab;

typedef struct {
    char p0[0x48];
    u16 flags;      /* 0x48 */
    char p4A[0x10];
    u16 first;      /* 0x5A: primeira linha da tabela, em blocos de 16 bytes */
} Obj;

s32 FUN_0017da20(Obj *o, s32 i)
{
    if (o && (o->flags & 2)) {
        Tab *t = (Tab *)((Entry *)o + o->first);
        s32 r = 0;

        if (t->v[i].set || t->v[i].clear)
            r = 1;
        return r;
    }
    return 0;
}
