#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F738D, 1");

typedef struct Block { s32 at; u32 size; } Block;
typedef struct Blocks { Block b[5]; } Blocks;

extern s8 D_003F738D;
extern s8 D_003FAAC8[2];
extern s32 D_003FAAC0[2];
extern Blocks D_005617A8[2];
extern void debug_print(s32, char *, ...);

extern char D_003CBB28[];

/* Reserva um bloco (multiplo de 16) na pilha de memoria atual e devolve o endereco. */
s32 FUN_00149010(u32 size, char *name)
{
    s32 at;

    debug_print(1, D_003CBB28, name, size);
    size = ((size + 15) >> 4) << 4;
    at = D_003FAAC0[D_003F738D];
    D_005617A8[D_003F738D].b[D_003FAAC8[D_003F738D]].at = at;
    D_005617A8[D_003F738D].b[D_003FAAC8[D_003F738D]].size = size;
    D_003FAAC8[D_003F738D]++;
    D_003FAAC0[D_003F738D] += size;
    return at;
}
