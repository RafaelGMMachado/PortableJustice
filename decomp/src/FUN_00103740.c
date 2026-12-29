/* Comando de script: soma um valor de todos os objetos resolvidos que são de um tipo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    void *pad;
    void *(*type)(void);
} VTable;

typedef struct {
    VTable *vt;
} Obj;

extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern void *FUN_0019d240(void *tmp);
extern void FUN_00184030(void *name, Obj **out, s32 max);
extern void *MonsterTrigger_type(void);
extern s32 lib_type_info_equal(void *a, void *b);
extern s32 FUN_001b42e8(Obj *o);

s32 script_monstersInTrigger(void *ctx, s32 *args)
{
    char tmp[0x110];
    Obj *list[0x200];
    s32 i;
    s32 sum = 0;

    FUN_0019d198(tmp, ctx, args[1]);
    FUN_00184030(FUN_0019d240(tmp), list, 0x200);
    for (i = 0; list[i]; i++) {
        void *t = list[i]->vt->type();

        if (lib_type_info_equal(t, MonsterTrigger_type()))
            sum += FUN_001b42e8(list[i]);
    }
    return sum;
}
