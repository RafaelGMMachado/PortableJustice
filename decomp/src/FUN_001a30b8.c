#include "../include/function_names.h"
asm(".extern D_003F7F90, 4");
asm(".extern D_003F7FA4, 4");
#include "../include/common.h"

typedef struct Ent { s32 f0; s32 *ref; s32 f8; s32 size; s32 f10; } Ent;

extern s32 D_003F7F90;
extern s32 D_003F7FA4;
extern s32 D_003FB07C;
extern Ent D_00697D38[];
extern char D_003D33F0[];

extern void debug_print(s32 a, char *fmt, ...);

void FUN_001a30b8(s32 *arg)
{
    s32 i;

    if (D_003F7F90 != 0) {
        i = *arg;
        debug_print(8, D_003D33F0, arg, i);
        D_003FB07C -= D_00697D38[i].size;
        while (i < D_003F7FA4 - 1) {
            s32 j = i + 1;
            s32 *r = D_00697D38[j].ref;
            Ent *d = &D_00697D38[i];
            Ent *sp = (Ent *)((char *)D_00697D38 + 0x14) + i;

            i = j;
            *r -= 1;
            *d = *sp;
        }
        D_003F7FA4--;
    }
}
