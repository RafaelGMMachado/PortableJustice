/* Diz se o nome existe (sem distinguir maiusculas) na lista em +0x24 da categoria. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct { const char *s; } FUN_0015cf08_Name;
typedef struct { u8 pad00[4]; u32 count; } FUN_0015cf08_List;
typedef struct { u8 pad00[0x24]; FUN_0015cf08_List list; } FUN_0015cf08_Group;

extern FUN_0015cf08_Group *FUN_0015c9f8(void *self, void *group);
extern FUN_0015cf08_Name **FUN_00384ea8(FUN_0015cf08_List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);

s32 GadsManagerImpl_v19(void *self, void *group, FUN_0015cf08_Name *name)
{
    FUN_0015cf08_Group *g;
    FUN_0015cf08_List *list;
    u32 i;

    g = FUN_0015c9f8(self, group);
    if (g == 0)
        return 0;
    list = &g->list;
    for (i = 0; i < list->count; i++) {
        if (lib_strcasecmp((*FUN_00384ea8(list, i))->s, name->s) == 0)
            return 1;
    }
    return 0;
}
