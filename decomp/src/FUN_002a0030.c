typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char p[0x1BC]; V3 a; V3 b; } Obj;

static inline f32 lensq(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

s32 FUN_002a0030(Obj *arg0) {
    if (lensq(&arg0->a) > 0.1f) {
        return 1;
    }
    if (lensq(&arg0->b) > 0.15f) {
        return 1;
    }
    return 0;
}
