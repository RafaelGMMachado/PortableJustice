/* FUN_002fe490: destrutor (g++ 2.95, hipotese): solta som/efeito, listas, membros e base; libera com o bit 0 de flags. */
#include "../include/function_names.h"
typedef int s32; typedef float f32;

__asm__(".extern D_003F9CD8, 4");

extern char D_003C55E0[];
extern char D_003E96E8[];
extern s32 D_003F9CD8;

extern void FUN_00173278(void *);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, s32, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void list_free_all(void *);
extern void FUN_001730e0(void *, s32);
extern void StandardModel_destroy(void *, s32);
extern void GameObject_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void boss_TheKeyPortal_destroy(char *self, s32 flags)
{
    char *m = self + 0xA8;

    *(char **)self = D_003C55E0;
    FUN_00173278(m);
    FUN_001a4038(*(s32 *)(self + 0x108));
    FUN_001a43f8(lump_get_entry(D_003E96E8, D_003F9CD8, 1), 0, 1.0f);
    list_free_all(self + 0x10C);
    list_free_all(self + 0xF8);
    FUN_001730e0(m, 2);
    StandardModel_destroy(self + 0x78, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
