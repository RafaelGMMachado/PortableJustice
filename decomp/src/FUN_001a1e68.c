/* Esvazia o canal n e a fila dele e avisa o processador de som. Nomes sao hipoteses. */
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

typedef struct Msg { s32 chan, a, b, c; } Msg;

extern Chan D_0069ACD0[];
extern void *lib_memset(void *, s32, s32);
extern s32 FUN_001a0e20(s32, void *, s32);

void stream_stop(s32 n)
{
    Msg m;
    s32 i;

    D_0069ACD0[n].name[0] = 0;
    D_0069ACD0[n].size = 0;
    D_0069ACD0[n].used = 0;
    D_0069ACD0[n].count = 0;
    D_0069ACD0[n].flags = 0;
    D_0069ACD0[n].free = 0;
    for (i = 0; i < 8; i++)
        lib_memset(&D_0069ACD0[n].parts[i], 0, sizeof(Part));
    m.chan = n;
    FUN_001a0e20(0x60, &m, sizeof(m));
}
