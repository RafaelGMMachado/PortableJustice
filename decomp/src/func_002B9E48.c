/* func_002B9E48: valor da trilha limitado pelo teto e por 0..1 (1 se nao existir). Nomes sao hipoteses. */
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

f32 StandardAnimation_v5(Obj *self, u8 age) {
    f32 r = 1.0f;

    if (self->count > 0) {
        s8 i = (s8)(self->count - 1) - (s8)age;

        if (i >= 0 && i < self->count) {
            f32 lo = 0.0f;

            r = fmin_(self->track[i].value, self->track[i].hi);
            r = fmax_(r, lo);
            r = fmin_(r, 1.0f);
        }
    }
    return r;
}
