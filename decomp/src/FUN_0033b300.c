#include "../include/function_names.h"
struct Src { float *x0; float *x4; float *x8; float *xC; float *x10; float *x14; };

extern float lib_cosf(float);
extern float lib_sinf(float);

float *FUN_0033b300(struct Src *s, float *m)
{
    if (!s)
        return m;
    if (s->x14) {
        float a = *s->x14;
        float r, sn;

        while (a < 0.0f)
            a += 360.0f;
        while (a >= 360.0f)
            a -= 360.0f;
        r = a * 0.017453292f;
        sn = lib_sinf(r);
        m[3] = m[0] = lib_cosf(r);
        m[1] = sn;
        m[2] = -sn;
    }
    if (s->x8) {
        float k = *s->x8;
        m[0] *= k;
        m[1] *= k;
    }
    if (s->xC) {
        float k = *s->xC;
        m[2] *= k;
        m[3] *= k;
    }
    if (s->x0)
        m[4] = *s->x0;
    if (s->x4)
        m[5] = *s->x4;
    return m;
}
