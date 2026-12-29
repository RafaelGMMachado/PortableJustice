/* Diz se o nome existe (sem distinguir maiúsculas) na lista da categoria. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct { const char *s; } FUN_0015ce70_Name;
typedef struct { u8 pad00[4]; u32 count; } FUN_0015ce70_List;
typedef struct { u8 pad00[0x10]; FUN_0015ce70_List list; } FUN_0015ce70_Group;

extern FUN_0015ce70_Group *FUN_0015c9f8(void *self, void *group);
extern FUN_0015ce70_Name **FUN_00384ea8(FUN_0015ce70_List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);

s32 GadsManagerImpl_v18(void *self, void *group, FUN_0015ce70_Name *name)
{
    FUN_0015ce70_Group *g;
    FUN_0015ce70_List *list;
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
