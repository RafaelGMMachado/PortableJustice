/* Indice do nome na lista em +0x24 da categoria, ou -1. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct { const char *s; } FUN_0015d8e8_Name;
typedef struct { u8 pad00[4]; u32 count; } FUN_0015d8e8_List;
typedef struct { u8 pad00[0x24]; FUN_0015d8e8_List list; } FUN_0015d8e8_Group;

extern FUN_0015d8e8_Group *FUN_0015c9f8(void *self, FUN_0015d8e8_Name *group);
extern FUN_0015d8e8_Name **FUN_00384ea8(FUN_0015d8e8_List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003CCCE8[];

s32 GadsManagerImpl_v23(void *self, FUN_0015d8e8_Name *group, FUN_0015d8e8_Name *name)
{
    FUN_0015d8e8_Group *g;
    FUN_0015d8e8_List *list;
    u32 i;

    g = FUN_0015c9f8(self, group);
    if (g == 0) {
        debug_print(0x800, D_003CCCE8, group->s, name->s);
        return -1;
    }
    list = &g->list;
    for (i = 0; i < list->count; i++) {
        if (lib_strcasecmp((*FUN_00384ea8(list, i))->s, name->s) == 0)
            return i;
    }
    return -1;
}
