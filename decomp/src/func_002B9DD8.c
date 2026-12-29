/* func_002B9DD8: zera a base de uma trilha e define o valor limitado a 0.99. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Track { f32 value; f32 lo; f32 hi; f32 pad[5]; } Track;
typedef struct Obj { u8 p0[8]; s8 count; u8 p9[0xB]; Track track[1]; } Obj;

static inline f32 fmin_(f32 a, f32 b) {
    f32 r;
#if defined(__mips__)
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 fmax_(f32 a, f32 b) {
    f32 r;
#if defined(__mips__)
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
#else
    r = a > b ? a : b;
#endif
    return r;
}

void StandardAnimation_v4(Obj *self, u8 age, f32 x) {
    if (self->count > 0) {
        s8 i = (s8)(self->count - 1) - (s8)age;

        if (i >= 0 && i < self->count) {
            self->track[i].lo = 0.0f;
            self->track[i].value = fmax_(self->track[i].lo, fmin_(x, 0.99f));
        }
    }
}
