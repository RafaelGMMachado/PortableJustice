#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Reader Reader;

extern void FUN_0032aea8(Reader *self);
extern u64 FUN_0032af18(Reader *self, s64 n);
extern s64 FUN_0032aeb8(Reader *self, s64 n);
extern f32 lib_floatdisf(s64 v);

typedef struct {
    /* 0x00 */ f32 mul[4];
    /* 0x10 */ f32 add[4];
} Color;

/* Lê um CXFORM do SWF; com alpha, também o quarto componente. */
void FUN_0032acc8(Reader *self, Color *c, s32 alpha)
{
    s32 hasAdd, hasMul, n;

    FUN_0032aea8(self);
    hasAdd = FUN_0032af18(self, 1) != 0;
    hasMul = FUN_0032af18(self, 1) != 0;
    n = FUN_0032af18(self, 4);
    if (hasMul) {
        c->mul[0] = lib_floatdisf(FUN_0032aeb8(self, n)) * EE_CONST(1.0f / 255.0f);
        c->mul[1] = lib_floatdisf(FUN_0032aeb8(self, n)) * EE_CONST(1.0f / 255.0f);
        c->mul[2] = lib_floatdisf(FUN_0032aeb8(self, n)) * EE_CONST(1.0f / 255.0f);
        if (alpha)
            c->mul[3] = lib_floatdisf(FUN_0032aeb8(self, n)) * EE_CONST(1.0f / 255.0f);
        else
            c->mul[3] = 1.0f;
    } else {
        c->mul[0] = 1.0f;
        c->mul[1] = 1.0f;
        c->mul[2] = 1.0f;
        c->mul[3] = 1.0f;
    }
    if (hasAdd) {
        c->add[0] = lib_floatdisf(FUN_0032aeb8(self, n));
        c->add[1] = lib_floatdisf(FUN_0032aeb8(self, n));
        c->add[2] = lib_floatdisf(FUN_0032aeb8(self, n));
        if (alpha)
            c->add[3] = lib_floatdisf(FUN_0032aeb8(self, n));
        else
            c->add[3] = 0.0f;
    } else {
        c->add[0] = 0.0f;
        c->add[1] = 0.0f;
        c->add[2] = 0.0f;
        c->add[3] = 0.0f;
    }
}
