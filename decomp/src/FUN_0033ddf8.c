#include "../include/common.h"

typedef struct {
    char pad00[0x40];
    /* 0x40 */ f32 unk40;
    char pad44[8];
    /* 0x4C */ f32 scale;
    char pad50[4];
    /* 0x54 */ f32 spacing;
    char pad58[4];
    /* 0x5C */ u16 height;
    char pad5E[0x16];
    /* 0x74 */ f32 lineHeight;
} EditText;

void FUN_0033ddf8(EditText *self, u16 height)
{
    f32 k, h, s;

    if (height <= 300) {
        self->height = 300;
        k = 0.012f;
    } else if (height <= 320) {
        self->height = 320;
        k = 0.014f;
    } else {
        self->height = 420;
        k = 0.07f;
    }
    s = self->height;
    h = s;
    s /= 1000.0f;
    self->scale = s;
    self->unk40 = s;
    self->spacing = s - k;
    self->lineHeight = s * h / 4.3f;
}
