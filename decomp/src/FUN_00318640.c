#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
typedef struct Item { char pad0[0x2C]; char *name; } Item;
struct Obj { char pad0[0x488]; s32 f488; };
extern char D_003EB830[];
s32 lib_strcasecmp(const char *a, const char *b);
s32 ScriptActor_v25(Obj *self, Item *item);

s32 boss_DDCloneFromCloner_v25(Obj *self, Item *item) {
    if (self->f488 != 0 && lib_strcasecmp(item->name, D_003EB830) == 0) {
        return 1;
    }
    return ScriptActor_v25(self, item);
}
