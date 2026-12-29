/* Junta as marcas do canal i: as do canal, se ele tem dados, e as de cada pedido da fila.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Part {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 x24;
    s32 x28;
    s32 x2c;
    s32 flags;
} Part;

typedef struct Chan {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 flags;
    s32 free;
    char p2c[0x18];
    Part parts[8];
    s32 count;
} Chan;

extern Chan D_0069ACD0[];

s32 stream_flags(s32 n)
{
    s32 r = 0;
    s32 i;

    if (D_0069ACD0[n].size)
        r = D_0069ACD0[n].flags;
    for (i = 0; i < D_0069ACD0[n].count; i++)
        r |= D_0069ACD0[n].parts[i].flags;
    return r;
}
