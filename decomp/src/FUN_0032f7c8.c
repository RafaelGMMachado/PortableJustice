#include "../include/function_names.h"
#include "../include/common.h"

/* Prepara o player Flash: mostra a memória livre e carrega pause e stats. */
typedef struct VEnt { s16 delta; s16 pad; s32 (*fn)(void *, s32); } VEnt;
typedef struct Db { VEnt *vt; } Db;

extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_001651b0(s32);
extern void debug_print(s32, const char *, ...);
extern void FUN_0019bf68(s32);
extern void *FUN_0017c778(s32);
extern void *lump_get_entry(char *, char *, s32);
extern void gads_manager_create(void);

asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA158, 4");
asm(".extern D_003FA15C, 4");
extern s32 D_003FA1A8, D_003FA164, D_003F7380, D_003FA1E8;
extern s32 *D_003FA158, *D_003FA15C;
extern s8 D_003FA818;
extern Db *D_003F7540;
extern char D_003ED538[], D_003ED588[], D_003ED598[], D_003ED5A8[], D_003ED5B8[];

void FUN_0032f7c8(void) {
    s32 blocks, heap;
    char *fmt = D_003ED538;

    blocks = FUN_0017b418() >> 10;
    heap = FUN_0017b4e0() >> 10;
    debug_print(0x40000, fmt, blocks, heap, FUN_001651b0(0));
    if (D_003FA1A8 != 0) {
        FUN_0019bf68(1);
    }
    if (D_003FA158 == 0) {
        D_003FA158 = FUN_0017c778(4);
        *D_003FA158 = 0;
    }
    if (D_003FA15C == 0) {
        D_003FA15C = FUN_0017c778(4);
        *D_003FA15C = 0;
    }
    lump_get_entry(D_003ED588, D_003ED598, 1);
    lump_get_entry(D_003ED5A8, D_003ED5B8, 1);
    D_003FA818 = -1;
    D_003FA164 = 0;
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    D_003FA1E8 = D_003F7540->vt[32].fn((u8 *)D_003F7540 + D_003F7540->vt[32].delta, D_003F7380);
    if (D_003FA1A8 != 0) {
        FUN_0019bf68(0);
    }
}
