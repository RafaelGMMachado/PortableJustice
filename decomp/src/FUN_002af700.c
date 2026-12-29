#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Self {
    VE *vt;          /* 0x00 */
    s16 roll;        /* 0x04 */
    char p6[0x60];
    s16 yaw;         /* 0x66 */
    char p68[8];
    s64 frame;       /* 0x70 */
    char p78[0xC];
    void *anim;      /* 0x84 */
    void *tex;       /* 0x88 */
} Self;

typedef V3 *(*GetPos)(void *);

extern C4 D_003F9998[];

extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00142168(Mat34 *, f32, f32, f32);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00172608(C4 *);
extern void FUN_00172710(void);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3, Mat34 *, void *, s64, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, int, s32, s32);
#endif
extern void FUN_00172898(void);

void MeteorPiece_v24(Self *self)
{
    Mat34 mtx;
    Mat34 *m = &mtx;
    C4 col;
    V3 pos;

    lib_memset(m, 0, sizeof(mtx));
    col = D_003F9998[0];
    {
        VE *e = &self->vt[1];
        pos = *((GetPos)e->fn)((char *)self + e->delta);
    }
    FUN_00172608(&col);
    FUN_00172710();
    FUN_00140fb0(m);
    FUN_00142168(m, pos.x, pos.y, pos.z);
    FUN_00141bf0(m, 2, self->roll);
    FUN_00141bf0(m, 0, self->yaw);
#ifdef __mips__
    gs_send_registers(self->anim, self->tex, 0, pos, m, 0, self->frame, 0, 0);
#else
    gs_send_registers(self->anim, self->tex, 0, BYREF_ARG(pos), m, 0, self->frame, 0, 0);
#endif
    FUN_00172898();
}
