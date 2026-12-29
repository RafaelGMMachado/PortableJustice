/* Comando de script: conta os objetos que o nome resolve, com o filtro global trocado. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s64 D_003F7D88;
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern void *FUN_0019d240(void *tmp);
extern void FUN_00184030(void *name, void **out, s32 max);

s32 script_countLiveObjects(void *ctx, u32 *args)
{
    char tmp[0x110];
    void *list[0x80];
    s64 old;
    s32 n;
    void *name;

    FUN_0019d198(tmp, ctx, args[1]);
    old = D_003F7D88;
    D_003F7D88 = 0x800000;
    name = FUN_0019d240(tmp);
    FUN_00184030(name, list, 0x80);
    D_003F7D88 = old;
    n = 0;
    while (list[n])
        n++;
    return n;
}
