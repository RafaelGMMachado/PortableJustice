typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct H__FUN_0018df00 { char buf[1024]; short id; short pad; unsigned char b[12]; };
typedef struct H__FUN_0018df00 H__FUN_0018df00;
struct Slot { char pad[0x72C]; u8 x; char pad2[7]; };
extern H__FUN_0018df00 D_00657480[64];
asm(".extern D_003F7EAC, 4");
extern s32 D_003F7EAC;
extern struct Slot D_006048D8[0x28];

void FUN_0018e3e8(void) {
    s32 i;

    for (i = 0; i < 0x40; i++)
        D_00657480[i].id = 0;
    D_003F7EAC = 1;
    for (i = 0; i < 0x28; i++)
        ((struct Slot *)(i * 0x734 + (char *)D_006048D8))->x = 0;
}
