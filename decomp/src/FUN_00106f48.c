/* Ajusta o último slot de eventos: limita o valor a 1 e recalcula a taxa a partir do dt. */
#include "../include/common.h"

typedef struct {
    char pad[8];
    f32 value;
    f32 neg;
    f32 limit;
} Slot;

extern Slot *FUN_00106ee0(void *o, int key);

static inline f32 fmin_asm(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

void FUN_00106f48(f32 dt, void *o, int key)
{
    Slot *s = FUN_00106ee0(o, key);
    f32 k;

    if (s) {
        s->value = fmin_asm(s->value, s->limit);
        if (s->value > 1.0f)
            s->value = 1.0f;
        if (dt < 0.016666668f)
            k = 1.0f;
        else
            k = 1.0f / (dt * 60.0f);
        s->neg = -k;
        s->limit = 1.0f;
    }
}
