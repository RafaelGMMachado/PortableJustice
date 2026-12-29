/* func_00273D08 (CreatureAnimation): valor da trilha limitado pelo teto e por 0..1 (1 se nao existir). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef float f32;

typedef struct Track { f32 value; f32 lo; f32 hi; f32 pad[5]; } Track;
typedef struct Anim { u8 p0[0xAC]; s8 count; u8 pAD[0xB]; Track track[1]; } Anim;
typedef struct CreatureAnimation { void *vt; Anim *anim; } CreatureAnimation;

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

static inline f32 track_value(Anim *self, u8 age) {
    f32 r = 1.0f;

    if (self->count > 0) {
        s8 i = (s8)(self->count - 1) - (s8)age;

        if (i >= 0 && i < self->count) {
            r = fmin_(self->track[i].value, self->track[i].hi);
            r = fmax_(r, 0.0f);
            r = fmin_(r, 1.0f);
        }
    }
    return r;
}

f32 CreatureAnimation_v5(CreatureAnimation *self, u8 age) {
    return track_value(self->anim, age);
}
