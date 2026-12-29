/* Índice do item com o nome dado, ou -1. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char *name; } Item;

asm(".extern D_003F7850, 4");
extern s32 D_003F7850;
extern Item *D_00575530[];
extern s32 lib_strcasecmp(const char *, const char *);

s32 FUN_00166820(const char *name)
{
    s32 i;

    for (i = 0; i < D_003F7850; i++) {
        if (lib_strcasecmp(D_00575530[i]->name, name) == 0)
            return i;
    }
    return -1;
}
