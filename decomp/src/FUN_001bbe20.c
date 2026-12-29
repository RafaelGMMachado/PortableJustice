#include "../include/function_names.h"
typedef int s32; typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][3]; } Mat43;
typedef struct { f32 m[4][4]; } Mat44;

extern V3 D_006BC8F0;
extern Mat43 D_006BC800;
extern Mat44 D_006BC830;
extern Mat44 D_006BC870;
extern Mat44 D_006BC8B0;
extern f32 D_003F8594;
asm(".extern D_003F8594, 4");

void *lib_memset(void *dst, s32 c, s32 n);
void FUN_00142168(Mat43 *m, f32 x, f32 y, f32 z);
void FUN_00142318(Mat43 *m, f32 s);
void matrix_projection(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
void FUN_00142038(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
void FUN_001420d0(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
Mat44 *FUN_00141430(Mat44 *out, Mat43 *a, Mat44 *b);
void frustum_build(Mat43 *m);

static inline void mat43_clear(Mat43 *m) { lib_memset(m, 0, sizeof(Mat43)); }
static inline void mat44_clear(Mat44 *m) { lib_memset(m, 0, sizeof(Mat44)); }

void world_set_view(V3 *pos, Mat43 *rot) {
    Mat43 view;
    Mat44 proj;
    f32 fov;

    mat43_clear(&view);
    mat44_clear(&proj);
    D_006BC8F0 = *pos;
    view = *rot;
    FUN_00142168(&view, -pos->x, -pos->y, -pos->z);
    fov = D_003F8594;
    D_006BC800 = view;
    matrix_projection(&proj, 1.0f, 0.46666667f, fov, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    FUN_00141430(&D_006BC830, &view, &proj);
    FUN_00142038(&proj, 1.0f, 0.46666667f, fov, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    FUN_00141430(&D_006BC8B0, &view, &proj);
    FUN_001420d0(&proj, 1.0f, 0.46666667f, fov, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    FUN_00142318(&view, 4.0f);
    FUN_00141430(&D_006BC870, &view, &proj);
    frustum_build(&D_006BC800);
}
