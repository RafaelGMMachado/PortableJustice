/* Empilha uma string no heap do script (mesma classe da FUN_0019cc70). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef int s32;

struct FUN_0019ca80_Self {
    u8 pad00[8];
    u8 amx[0xD4];        /* 0x08 */
    u8 depth;            /* 0xDC */
    u8 padDD[3];
    s32 addr[4];         /* 0xE0 */
    s32 used[4];         /* 0xF0 */
    s32 busy;            /* 0x100 */
};

extern s32 lib_strlen(const char *s); /* strlen */
extern s32 FUN_00325d98(void *amx, s32 cells, s32 *amx_addr, s32 **phys_addr); /* amx_Allot */
extern s32 FUN_00325f38(s32 *dest, const char *source, s32 pack, s32 use_wchar); /* amx_SetString */

void ScriptFile_v3(struct FUN_0019ca80_Self *self, const char *str)
{
    s32 *phys;

    if (self->busy != 0 || self->depth >= 4 || str == 0)
        return;
    phys = 0;
    if (FUN_00325d98(self->amx, lib_strlen(str) + 1, &self->addr[self->depth], &phys) == 0) {
        FUN_00325f38(phys, str, 0, 0);
        self->used[self->depth] = 1;
    }
    self->depth++;
}
