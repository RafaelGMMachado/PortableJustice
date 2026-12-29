/* Índice do nome na lista da categoria, ou -1. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct { const char *s; } FUN_0015d840_Name;
typedef struct { u8 pad00[4]; u32 count; } FUN_0015d840_List;
typedef struct { u8 pad00[0x10]; FUN_0015d840_List list; } FUN_0015d840_Group;

extern FUN_0015d840_Group *FUN_0015c9f8(void *self, FUN_0015d840_Name *group);
extern FUN_0015d840_Name **FUN_00384ea8(FUN_0015d840_List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003CCCA0[];

s32 GadsManagerImpl_v22(void *self, FUN_0015d840_Name *group, FUN_0015d840_Name *name)
{
    FUN_0015d840_Group *g;
    FUN_0015d840_List *list;
    u32 i;

    g = FUN_0015c9f8(self, group);
    if (g == 0) {
        debug_print(0x800, D_003CCCA0, group->s, name->s);
        return -1;
    }
    list = &g->list;
    for (i = 0; i < list->count; i++) {
        if (lib_strcasecmp((*FUN_00384ea8(list, i))->s, name->s) == 0)
            return i;
    }
    return -1;
}
