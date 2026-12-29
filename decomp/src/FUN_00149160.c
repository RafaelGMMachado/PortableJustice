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

extern char D_003CBB60[];

/* Libera o ultimo bloco da pilha de memoria atual. */
void FUN_00149160(void)
{
    debug_print(1, D_003CBB60, D_005617A8[D_003F738D].b[D_003FAAC8[D_003F738D] - 1].size >> 10);
    D_003FAAC0[D_003F738D] -= D_005617A8[D_003F738D].b[D_003FAAC8[D_003F738D] - 1].size;
    D_003FAAC8[D_003F738D]--;
}
