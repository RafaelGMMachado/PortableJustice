typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002f4468(void *);                             /* extern */
s32 FUN_002f4738(void *);                             /* extern */
s32 FUN_002f47f8(void *);                             /* extern */

void FUN_002f4388(void *arg0) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((char *)arg0 + 0x48C));
    switch (temp_v1) {                              /* irregular */
    case 0:
        FUN_002f4468(arg0);
        return;
    case 1:
        FUN_002f4738(arg0);
        break;
    case 2:
        FUN_002f47f8(arg0);
        break;
    }
}