/* Realoca o buffer de texturas e confere a memoria livre (nomes sao hipoteses). */
#include "../include/function_names.h"
asm(".extern D_003F8454, 4");
asm(".extern D_003F8458, 4");
asm(".extern D_003F845C, 1");
asm(".extern D_003F84A0, 1");
asm(".extern D_003F84A4, 4");
asm(".extern D_003F84A8, 4");
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

extern u8 *D_003F8454;
extern u8 *D_003F8458;
extern u8 *D_003FB11C;
extern s8 D_003F845C;
extern s8 D_003F84A0;
extern s32 D_003F84A4;
extern s32 D_003F84A8;
extern char D_003D5628[], D_003D5798[], D_003D57C8[], D_003D5820[];
extern void heap_shutdown_all(void);
extern void FUN_00350a48(const char *, ...);
extern void heap_free(void *);
extern u8 *FUN_0017b478(s32, const char *);
extern s32 FUN_0014fd40(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_0017b418(void);
extern void FUN_0017b3f0(void);
extern void debug_print(s32, const char *, ...);

void texture_buffer_realloc(void)
{
    u8 *p, *q;

    heap_shutdown_all();
    FUN_00350a48(D_003D5798);
    if (D_003F8454)
        heap_free(D_003F8454);
    p = FUN_0017b478(0x500100, D_003D5628);
    q = (u8 *)(((__PTRDIFF_TYPE__)p + 0x7F) & -0x80);
    D_003F84A0 = 1;
    D_003F8454 = p;
    D_003F8458 = q;
    D_003FB11C = q + 0x70;
    D_003F845C = 0;
    if (FUN_0014fd40() == 0) {
        if (FUN_0017b4e0() < D_003F84A8) {
            debug_print(0x20, D_003D57C8, D_003F84A8, FUN_0017b4e0());
            FUN_0017b3f0();
        }
        if (FUN_0017b418() < D_003F84A4) {
            debug_print(0x20, D_003D5820, D_003F84A4, FUN_0017b418());
            FUN_0017b3f0();
        }
    }
}
