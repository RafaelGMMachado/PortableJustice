/* FUN_0021f178: destrutor (g++ 2.95, hipotese): solta som/efeito, listas, membros e base; libera com o bit 0 de flags. */
#include "../include/function_names.h"
typedef int s32; typedef float f32;

__asm__(".extern D_003F9CD8, 4");

extern char D_003BA1B0[];
extern char D_003E96E8[];
extern s32 D_003F9CD8;

extern void FUN_00173278(void *);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, s32, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void list_free_all(void *);
extern void FUN_001730e0(void *, s32);
extern void FUN_001730e0(void *, s32);
extern void Spell_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void SpellFireBlast_destroy(char *self, s32 flags)
{
    char *m = self + 0x80;

    *(char **)((char *)self + 0x2C) = D_003BA1B0;
    FUN_00173278(m);
    
    
    FUN_001730e0(m, 2);
    
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
