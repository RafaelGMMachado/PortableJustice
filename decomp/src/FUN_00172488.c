#include "../include/function_names.h"
typedef float f32;
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 dir; V3 view; V3 half; } Light;
extern Light D_00576068;
extern f32 D_006BC800[];
extern V3 D_005760D8;
extern V3 D_005760E8;
extern void FUN_001427d0(V3 *, f32 *, V3 *);
extern f32 sqrtf(f32);

/* No EE 1/0 dá o maior float, e zero vezes ele é zero; com infinito daria NaN. */
#ifdef __mips__
#define INVERSE(x) (1.0f / (x))
#else
static inline f32 INVERSE(f32 x) { return x != 0.0f ? 1.0f / x : 3.4028235e38f; }
#endif

void task_transformSceneLight(void)
{
    V3 h;
    f32 inv;

    FUN_001427d0(&D_00576068.view, D_006BC800, &D_00576068.dir);
//BEGIN
    h.x = -D_00576068.dir.x;
    h.y = -D_00576068.dir.y;
    h.z = D_00576068.dir.z * 0.5f;
    D_00576068.view.z = -D_00576068.view.z;
    D_005760D8 = D_00576068.view;
//END
    inv = INVERSE(sqrtf(h.x * h.x + h.y * h.y + h.z * h.z));
    h.x *= inv;
    h.y *= inv;
    h.z *= inv;
    FUN_001427d0(&D_00576068.half, D_006BC800, &h);
    D_00576068.half.z = -D_00576068.half.z;
    D_005760E8 = D_00576068.half;
}
