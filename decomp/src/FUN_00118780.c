#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 f0;
    f32 y;       /* 0x04 */
    f32 z;       /* 0x08 */
    char padC[0x8];
    f32 dy;      /* 0x14 */
    s32 f18;
    s32 cx;      /* 0x1C */
    s32 width;   /* 0x20 */
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 full;    /* 0x34 */
    s32 f38;
    s32 f3C;
    s32 left;    /* 0x40 */
    s32 right;   /* 0x44 */
    s32 top;     /* 0x48 */
    s32 bottom;  /* 0x4C */
    char pad50[0x8];
    s32 f58;
} Panel;

extern struct { s32 v; } D_003F7588;
extern s32 D_003FA1A8;
extern s32 FUN_0019c1a0(s32 x);
extern s32 FUN_0019c1c8(s32 y);
extern s32 FUN_0019c4d0(void);
extern s32 FUN_0019c588(void);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);

void FUN_00118780(Panel *self, s32 full)
{
    if (D_003FA1A8) {
        self->cx = FUN_0019c1a0(0x18E);
        self->f28 = 0x2E4;
    } else {
        self->cx = FUN_0019c1a0(0x140);
        self->f28 = 0x1F4;
    }
    if (full) {
        self->left = 0;
        self->right = screen_width();
        self->top = 0;
        self->bottom = FUN_0031c488();
        self->f58 = D_003F7588.v;
        self->f30 = 1;
    } else {
        self->left = self->cx - FUN_0019c1a0(0x82);
        self->right = self->cx + FUN_0019c1a0(0x82);
        self->top = FUN_0019c4d0() + FUN_0019c1c8(0xAC);
        self->bottom = FUN_0019c588() - FUN_0019c1c8(0x1E);
        self->f58 = D_003F7588.v;
        self->f30 = 1;
    }
    self->full = full;
    self->f38 = 1;
    self->width = self->right - self->left;
    self->y = (f32)self->bottom + self->dy;
    self->z = 99999.0f;
    self->f3C = 0;
}
