#include "../include/function_names.h"
struct Slot { float a; float b; char pad[24]; };
struct In { char pad[0xAC]; signed char n; char pad2[0xB8 - 0xAD]; struct Slot s[1]; };
struct Out { int w0; struct In *in; };

static inline float fmin_s(float a, float b)
{
    float r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline float fmax_s(float a, float b)
{
    float r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

void CreatureAnimation_v4(struct Out *o, unsigned char k, float x)
{
    struct In *in = o->in;
    int n = in->n;

    if (n > 0) {
        int kk = (signed char)k;
        signed char i = (unsigned char)in->n - 1 - kk;
        if (i >= 0 && i < n) {
            float m = fmin_s(x, 1.0f);
            in->s[i].b = 0;
            o->in->s[i].a = fmax_s(in->s[i].b, m);
        }
    }
}
