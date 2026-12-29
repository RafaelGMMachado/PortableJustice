#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x0, x1, y0, y1; } Rect;

typedef struct {
    char pad00[0x30];
    /* 0x30 */ Rect rect;
    char pad40[0x2C];
    /* 0x6C */ s32 width;
    /* 0x70 */ s32 height;
} EditText;

extern s32 screen_scale_x(f32 v);
extern s32 FUN_0019c088(f32 v);

void FUN_0033dcd0(EditText *self, Rect *r)
{
    self->rect = *r;
    self->width = screen_scale_x(r->x1 - r->x0);
    self->height = FUN_0019c088(r->y1 - r->y0);
}
