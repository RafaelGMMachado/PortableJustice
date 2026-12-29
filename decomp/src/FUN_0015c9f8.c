#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7490, 4");

typedef struct { const char *name; } Info;
typedef struct { s32 f0; Info *info; } Entry;
typedef struct { s32 f0; u32 count; } List;
typedef struct { s32 f0; List list; } Cache;

extern Entry *D_003F7490;
extern s32 lib_strcasecmp(const char *a, const char *b);
extern Entry **FUN_00384f10(List *list, u32 index);

Entry *FUN_0015c9f8(Cache *self, const Info *key)
{
    List *list;
    u32 i;

    if (D_003F7490 != 0 && D_003F7490->info != 0 && lib_strcasecmp(D_003F7490->info->name, key->name) == 0) {
        return D_003F7490;
    }
    list = &self->list;
    for (i = list->count; i != 0; ) {
        i--;
        if (lib_strcasecmp((*FUN_00384f10(list, i))->info->name, key->name) == 0) {
            D_003F7490 = *FUN_00384f10(list, i);
            return *FUN_00384f10(list, i);
        }
    }
    return 0;
}
