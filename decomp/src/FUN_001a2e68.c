typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct E20 { char pad[16]; s8 v; char r[3]; } E20;
asm(".extern D_003F7FA4, 4");
extern s32 D_003F7FA4;
extern E20 D_00697D38[];

void FUN_001a2e68(s32 arg0) {
    s32 i;
    E20 *e;

    i = 0;
    if (D_003F7FA4 > 0) {
        do {
            e = &D_00697D38[i];
            if (e->v < arg0) {
                e->v = arg0;
            }
            i += 1;
        } while (i < D_003F7FA4);
    }
}
