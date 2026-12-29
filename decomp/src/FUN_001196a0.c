#include "../include/function_names.h"
asm(".extern D_003F7178, 4");
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern struct Ram_D_003A5460 D_003A5460; /* last_stage_completed_text */
extern struct Ram_D_003A5470 D_003A5470; /* story_section */
extern char D_003A5480[];
extern int D_003F7178;
extern s8 D_003F7190[]; /* deduzido */
extern int D_003F7880;
extern int D_003FAD58;
extern s8 D_00575A18[];
extern s8 D_00575A21[];
void FUN_00117160(int a0, int a1);
void FUN_00119268(char *, int, int, int);
void FUN_00147c78(int a0);
void FUN_001a7128(int a0);
void FUN_001a7130(int a0);
void menu_movie_stop(int a0);
struct Ram_D_003A5460 {
    /* 0x00 */ s8 unk0;                             /* inferred */
    /* 0x01 */ u32 f1;
    /* 0x05 */ char pad5[0xB];                      /* maybe part of f1[3]s32 */
} __attribute__((packed));                                                  /* size = 0x10 */

struct Ram_D_003A5470 {
    /* 0x00 */ s8 unk0;                             /* inferred */
    /* 0x01 */ u32 f1;
    /* 0x05 */ char pad5[0xB];                      /* maybe part of f1[3]s32 */
} __attribute__((packed));                                                  /* size = 0x10 */

s32 FUN_0018a0a8();                                   /* extern */
s32 pad_read_all();                                   /* extern */
s32 lib_strcmp(s8 *, s8 *);                       /* extern */
s32 lib_strcpy(s8 *, struct Ram_D_003A5460 *);      /* extern */
extern s32 D_003F7180;
extern u8 D_003F71B0[];

void FUN_001196a0(void) {
    if (lib_strcmp(D_00575A21, D_003F7190) == 0) {
        D_003F7880 = 1;
    }
    if (D_003FAD58 != 0) {
        D_003F7880 = 0x65;
    }
    if (*D_003A5480 != 0) {
        FUN_00147c78(1);
    } else if (D_003F7880 == 0) {
        FUN_00147c78(4);
    }
    if (D_003A5460.unk0 != 0) {
        lib_strcpy(D_00575A18, &D_003A5460);
    }
    D_003A5460.unk0 = 0;
    D_003A5470.unk0 = 0;
    FUN_0018a0a8();
    pad_read_all();
    D_003F7178 = 0;
    D_003F7180 = 0;
    menu_movie_stop(*D_00575A18 != 0);
    if (*D_003A5480 != 0) {
        FUN_00119268(D_003A5480, 1, 0, 0x800);
        *D_003A5480 = 0;
        return;
    }
    if (D_003F7880 != 0) {
        *D_00575A18 = (s8) D_003F71B0[0];
        return;
    }
    FUN_001a7130(0x3C);
    FUN_001a7128(0x3C);
    FUN_00117160(0xA, 0);
}
