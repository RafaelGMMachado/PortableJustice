#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F7E94, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Ent {
    V3 p;
    f32 f0C;
    f32 f10;
    u8 b14, b15, b16, b17;
    s32 i18;
    s16 h1C;
    s16 h1E;
} Ent;

extern u32 D_003F7E94;
extern Ent D_005EDD00[];
extern char D_003D1E88[];
extern char D_003D1EC8[];
extern void debug_print(s32, ...);
extern f32 FUN_0031c688(void);

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline const s32 *imax(const s32 *a, const s32 *b)
{
    return *a < *b ? b : a;
}

void face_sprite_add(BYREF_PARAM(V3, v), f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s16 h1C, s32 h1E)
{ BYREF_LOCAL(V3, v)
    Ent *e;
    s32 hi;
    s32 lo;

    if (D_003F7E94 >= 256) {
        debug_print(2, D_003D1E88, D_003D1EC8, 0x789);
        return;
    }
    e = &D_005EDD00[D_003F7E94++];
    e->p = v;
    e->f10 = f10;
    e->f0C = scale * FUN_0031c688();
    hi = 128;
    lo = 0;
    x = (s32)(*imax(&lo, imin(&hi, &x)) * 0.65f + 0.5f);
    e->h1C = h1C;
    e->b14 = b14;
    e->b15 = b15;
    e->b16 = b16;
    e->i18 = i18;
    e->h1E = h1E;
    e->b17 = x;
}
