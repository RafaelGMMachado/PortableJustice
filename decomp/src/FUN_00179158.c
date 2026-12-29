/* FUN_00179158: marcadores do minimapa */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct Mark { V2 pos; s32 icon; s32 pad[2]; s32 cond; s32 handle; } Mark; /* 0x1C */

extern Mark D_005B6A80[];
extern s32 D_003FAE18;
extern f32 D_003FAE08;
extern f32 D_003FAE0C;
extern u8 D_005B6BD0[];

extern s32 FUN_0019d2d8(s32);
extern void *level_script_get(void);
typedef struct VE { s16 d; s16 pad; s32 (*f)(char *, s32); } VE;
extern s32 *FUN_00380ef8(void *);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
#ifdef __mips__
extern void FUN_00178f48(f32, V2 *, V2 *, f32, f32, f32, f32 *, f32 *);
extern void FUN_001afa90(f32, f32, f32, f32, f32, s32, s32, s32);
#else /* no EE, inteiros e floats vão em registradores separados; fora dele, vale a ordem da definição */
extern void FUN_00178f48(V2 *, V2 *, f32 *, f32 *, f32, f32, f32, f32);
extern void FUN_001afa90(s32, f32, f32, f32, f32, f32, s32, s32);
#define FUN_00178f48(yaw, at, pos, scale, cx, cy, x, y) FUN_00178f48(at, pos, x, y, yaw, scale, cx, cy)
#define FUN_001afa90(x, y, angle, scale, z, img, ctx, color) FUN_001afa90(img, x, y, angle, scale, z, ctx, color)
#endif

static inline s32 iround(f32 f)
{
    if (f >= 0.0f)
        return (s32)(f + 0.5f);
    return (s32)(f - 0.5f);
}

void FUN_00179158(f32 ox, f32 oy, f32 axx, f32 axy, f32 ayx, f32 ayy, f32 line, f32 cx, f32 cy, f32 scale, f32 yaw, V2 *at)
{
    s32 i;
    V2 ta, tb;
    f32 sx, sy;
    for (i = 0; i < D_003FAE18; i++) {
        s32 *hp;
        if (D_005B6A80[i].cond == 0 || FUN_0019d2d8(D_005B6A80[i].cond) != 0) {
            hp = &D_005B6A80[i].handle;
            if (*hp != 0) {
                char *o = (char *)FUN_00380ef8(level_script_get());
                VE *e = (VE *)(*(char **)o + 0x20);
                if (e->f(o + e->d, *hp) == 0)
                    continue;
            }
            {
                f32 px, py, fx, fy;
                s32 tx, ty; u32 a, c, v;
                ta = *at;
                tb = D_005B6A80[i].pos;
                FUN_00178f48(yaw, &ta, &tb, scale, cx, cy, &sx, &sy);
                px = D_005B6A80[i].pos.x * 0.0083f;
                py = D_005B6A80[i].pos.y * 0.0083f;
                fx = D_003FAE08 + px;
                fy = D_003FAE0C + py;
                tx = iround(fx);
                ty = iround(fy);
                { u8 *q = tx * 2 + ty * 0x1B0 + D_005B6BD0; a = q[1] >> 4; }
                v = a;
                if (a != 0)
                    v = (a + 1) * 16;
                a = v;
                if ((s32)a >= 0x100)
                    a = 0xFFU;
                c = a;
                if (c != 0) {
                    sx = (f32)(screen_width() >> 1) + sx;
                    sy = (f32)(FUN_0031c488() >> 1) + sy;
                    FUN_001afa90(sx, sy, 0.0f, line, 50.0f, D_005B6A80[i].icon, 5, (c << 24) | 0x808080);
                }
            }
        }
    }
}
