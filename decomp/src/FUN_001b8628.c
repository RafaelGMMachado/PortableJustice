typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Plane {
    f32 x, y, z, w;
} Plane;

typedef struct Box {
    f32 x[2];
    f32 y[2];
    f32 z[2];
} Box;

extern Plane D_006BF008[6];
extern s8 D_006C1DE0[6][3];

s32 FUN_001b8628(Box *box, s32 mask)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if ((mask >> i) & 1) {
            continue;
        }
        {
            f32 dn = D_006BF008[i].w;
            dn += D_006BF008[i].x * *((s8)(D_006C1DE0[i][0] ^ 1) + box->x);
            dn += D_006BF008[i].y * *((s8)(D_006C1DE0[i][1] ^ 1) + box->y);
            dn += D_006BF008[i].z * *((s8)(D_006C1DE0[i][2] ^ 1) + box->z);
            if (dn >= 0.0f) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}
