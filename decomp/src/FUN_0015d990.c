/* Item `index` da lista da categoria, com mensagens de erro. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;

typedef struct { const char *s; } FUN_0015d990_Name;
typedef struct { u8 pad00[8]; s32 count; u8 pad0C[4]; u8 list[4]; } FUN_0015d990_Group;

extern FUN_0015d990_Group *FUN_0015c9f8(void *self, FUN_0015d990_Name *group);
extern void ***FUN_00384ea8(void *list, s32 index);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003CCD30[];
extern const char D_003CCD78[];

void *GadsManagerImpl_v24(void *self, FUN_0015d990_Name *group, s32 index)
{
    FUN_0015d990_Group *g;

    g = FUN_0015c9f8(self, group);
    if (g == 0) {
        debug_print(0x800, D_003CCD30, group->s, index);
        return 0;
    }
    if (index < 0 || index >= g->count) {
        debug_print(0x800, D_003CCD78, group->s, index, index, g->count - 1);
        return 0;
    }
    return **FUN_00384ea8(g->list, index);
}
