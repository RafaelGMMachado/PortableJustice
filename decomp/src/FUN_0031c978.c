#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Monta o nome de cada controle: "porta + letra da vaga" com multitap, so o numero sem ele. */
asm(".extern D_003F9EB0, 2");
extern s8 D_003F9EB0[2];
extern s8 D_003FAF90[4];
extern char D_003F9EC0[], D_003F9EC8[];
extern void FUN_0031cde8(s32, s32 *, s32 *);
extern char *pad_input(s32);
extern s32 lib_sprintf(char *, const char *, ...);

void pad_set_names(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        s32 port, slot;
        FUN_0031cde8(i, &port, &slot);
        if (D_003F9EB0[port] >= 2)
            lib_sprintf(pad_input(i), D_003F9EC0, port + 1, D_003FAF90[slot] + 'A');
        else
            lib_sprintf(pad_input(i), D_003F9EC8, D_003FAF90[port] + 1);
    }
}
