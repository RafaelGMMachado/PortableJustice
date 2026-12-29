typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

extern V3 D_006BEF50;
extern f32 D_003FB188;
extern void *D_003FB18C;
extern f32 D_003FB190;
extern f32 FUN_001bc138(void *, V3 *, V3 *, s32, f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

s32 FUN_001b6cc8(V3 *p)
{
    f32 dx = p->x - D_006BEF50.x;
    f32 dy = p->y - D_006BEF50.y;
    f32 d = dx * dx + dy * dy;
    V3 pos;
    V3 dir;

    if (d > D_003FB190)
        return 1;
    if (D_003FB190 > 14400.0f && d < 14400.0f)
        return 0;
    v3_set(&pos, p->x, p->y, D_003FB188);
    v3_set(&dir, D_006BEF50.x - p->x, D_006BEF50.y - p->y, 0.0f);
    if (FUN_001bc138(D_003FB18C, &pos, &dir, 0, 1200.0f) < 0.98f)
        return 1;
    return 0;
}
