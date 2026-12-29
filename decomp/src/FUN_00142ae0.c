typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct Q { f32 x, y, z, w; } Q;
Q *FUN_00142ae0(Q *out, Q *a, Q *b) {
    Q r;
    r.w = (a->w * b->w) - ((a->x * b->x) + (a->y * b->y) + (a->z * b->z));
    r.x = (a->w * b->x) + (b->w * a->x) + ((a->y * b->z) - (a->z * b->y));
    r.y = (a->w * b->y) + (b->w * a->y) + ((a->z * b->x) - (a->x * b->z));
    r.z = (a->w * b->z) + (b->w * a->z) + ((a->x * b->y) - (a->y * b->x));
    *out = r;
    return out;
}
