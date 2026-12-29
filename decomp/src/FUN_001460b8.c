#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003CB9D8[]; /* deduzido */
extern int D_003FAAB0;
void FUN_00146030(void);
void FUN_00146038(char *, s32, s32);
s32 FUN_00344848(s32);                                  /* extern */
s32 FUN_0034c238(s32);                                  /* extern */
s32 FUN_0034c9d8(s32);                                  /* extern */
s32 sceSifInitRpc(s32);                                  /* extern */
s32 FUN_003526f8();                                   /* extern */
s32 FUN_00352e10();                                   /* extern */
s32 FUN_00353190();                                   /* extern */
s32 FUN_00353a58();                                 /* extern */
s32 FUN_00353aa8(char *);                             /* extern */
extern char D_003CB9F8[];
extern char D_003CBA08[];
extern char D_003CBA18[];
extern char D_003CBA28[];
extern char D_003CBA38[];
extern char D_003CBA48[];
extern char D_003CBA58[];
extern char D_003CBA68[];

#ifdef __mips__
#define JAL_NOP_A asm volatile(".set noreorder");
#define JAL_NOP_B asm volatile("nop\n\t.set reorder");
#else
#define JAL_NOP_A
#define JAL_NOP_B
#endif
void iop_init(void) {
    s32 ok;
    sceSifInitRpc(0);
    FUN_0034c238(0);
    do {

    } while (FUN_00353aa8(D_003CB9D8) == 0);
    do {
        JAL_NOP_A
        ok = FUN_00353a58();
        JAL_NOP_B
    } while (ok == 0);
    sceSifInitRpc(0);
    FUN_00353190();
    FUN_003526f8();
    FUN_0034c238(0);
    FUN_0034c9d8(2);
    FUN_00146030();
    FUN_00146038(D_003CB9F8, 0, 0);
    FUN_00146038(D_003CBA08, 0, 0);
    FUN_00146038(D_003CBA18, 0, 0);
    FUN_00146038(D_003CBA28, 0, 0);
    FUN_00146038(D_003CBA38, 0, 0);
    FUN_00146038(D_003CBA48, 0, 0);
    FUN_00146038(D_003CBA58, 0, 0);
    FUN_00146038(D_003CBA68, 0, 0);
    if (D_003FAAB0 < 0) {
        FUN_00344848(0);
    }
    FUN_00352e10();
}
