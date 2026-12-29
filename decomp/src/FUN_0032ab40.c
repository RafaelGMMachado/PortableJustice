#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Reader Reader;

extern void FUN_0032aea8(Reader *self);
extern u64 FUN_0032af18(Reader *self, s64 n);
extern s64 FUN_0032aeb8(Reader *self, s64 n);
extern f32 lib_floatdisf(s64 v);

/* Lê um MATRIX do SWF: escala e rotação em 16.16, translação em twips. */
void FUN_0032ab40(Reader *self, f32 *m)
{
    FUN_0032aea8(self);
    if (FUN_0032af18(self, 1)) {
        s32 n = FUN_0032af18(self, 5);

        m[0] = lib_floatdisf(FUN_0032aeb8(self, n)) * (1.0f / 65536.0f);
        m[3] = lib_floatdisf(FUN_0032aeb8(self, n)) * (1.0f / 65536.0f);
    } else {
        m[3] = m[0] = 1.0f;
    }
    if (FUN_0032af18(self, 1)) {
        s32 n = FUN_0032af18(self, 5);

        m[1] = lib_floatdisf(FUN_0032aeb8(self, n)) * (1.0f / 65536.0f);
        m[2] = lib_floatdisf(FUN_0032aeb8(self, n)) * (1.0f / 65536.0f);
    } else {
        m[1] = 0.0f;
        m[2] = 0.0f;
    }
    {
        s32 n = FUN_0032af18(self, 5);

        m[4] = lib_floatdisf(FUN_0032aeb8(self, n)) * 0.05f;
        m[5] = lib_floatdisf(FUN_0032aeb8(self, n)) * 0.05f;
    }
}
