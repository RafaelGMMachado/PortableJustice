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

extern Plane D_006BEF60[6];
extern s8 D_006C1DC8[6][3];

s32 FUN_001b84e8(Box *box, s32 mask)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if ((mask >> i) & 1) {
            continue;
        }
        {
            s8 *n = D_006C1DC8[i];
            Plane *p = &D_006BEF60[i];
            f32 dp = D_006BEF60[i].w + p->x * *(n[0] + box->x);
            f32 dn = D_006BEF60[i].w + p->x * *((s8)(n[0] ^ 1) + box->x);
            dp += p->y * *(n[1] + box->y);
            dp += p->z * *(n[2] + box->z);
            dn += p->y * *((s8)(n[1] ^ 1) + box->y);
            dn += p->z * *((s8)(n[2] ^ 1) + box->z);
            if (dp < 0.0f) {
                return 0;
            }
            if (dn >= 0.0f) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}
