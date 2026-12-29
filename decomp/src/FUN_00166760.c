typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F7850, 4");
extern s32 D_003F7850;
extern void *D_00575530[];
extern void FUN_00167690(void *o, s32 f);

void FUN_00166760(void *obj) {
    s32 i = 0;
    if (D_003F7850 > 0) {
        do {
            if (D_00575530[i] == obj) {
                s32 n;
                s32 j;
                if (obj != 0)
                    FUN_00167690(obj, 3);
                n = D_003F7850;
                for (j = i + 1; j < n; j++)
                    D_00575530[j - 1] = D_00575530[j];
                break;
            }
            i++;
        } while (i < D_003F7850);
    }
    D_003F7850 -= 1;
}
