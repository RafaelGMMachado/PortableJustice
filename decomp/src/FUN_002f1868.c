typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct S__FUN_002f1b40 { char pad0[1164]; int a; int b; char pad1[44]; int c; };
void FUN_002ca978(void *, int);
int FUN_002cb4b0(void *);
void FUN_002f1b40(struct S__FUN_002f1b40 *a0, s32 a1);
static inline s32 gt(s32 a, s32 b) { return a > b; }
f32 FUN_002ca018(struct S__FUN_002f1b40 *, s32);      /* extern */
s32 FUN_002ec448(struct S__FUN_002f1b40 *);      /* extern */
s32 FUN_002f00a8(struct S__FUN_002f1b40 *);      /* extern */
s32 FUN_002f1c90(struct S__FUN_002f1b40 *, s32);        /* extern */
extern u32 D_003F7278;
extern f32 D_003FBD08;
extern f32 D_003FBD0C;

void FUN_002f1868(struct S__FUN_002f1b40 *arg0) {
    f32 temp_f0;
    u32 temp_a1;
    u32 temp_a1_2;

    if ((FUN_002cb4b0(arg0) != 0) && ((*(s32 *)((char *)arg0 + 0x504)) == 0)) {
        FUN_002ca978(arg0, 3);
        temp_f0 = FUN_002ca018(arg0, 3);
        if ((D_003FBD08 < temp_f0) && (temp_f0 < D_003FBD0C)) {
            FUN_002f1b40(arg0, 0);
            return;
        }
        if (temp_f0 < D_003FBD08) {
            if (temp_f0 > 36.0f) {
                temp_a1 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
                D_003F7278 = temp_a1;
                if ((s32) ((u32) (temp_a1 >> 0x10) % 100U) < 0x4B) {
                    if (gt(*(s32 *)((char *)arg0 + 0x514), 0x258)) {
                        FUN_002ec448(arg0);
                        return;
                    }
                    goto block_11;
                }
block_11:
                FUN_002f1c90(arg0, 0x12C);
                return;
            }
            temp_a1_2 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
            D_003F7278 = temp_a1_2;
            if ((s32) ((u32) (temp_a1_2 >> 0x10) % 100U) < 0x32) {
                FUN_002f00a8(arg0);
                return;
            }
            FUN_002f1c90(arg0, 0x12C);
        }
    }
}
