#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern void FUN_00259900(void *o, u32 flags, f32 damage, f32 len, f32 arc, f32 height, f32 size);

static inline f32 fmax_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 fmin_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 fclamp(f32 x, f32 lo, f32 hi) {
    return fmin_s(hi, fmax_s(lo, x));
}

/* Comando de script: ataque em arco do ator args[1] (nomes sao hipoteses). */
s32 FUN_00262350(void *ctx, s32 *args) {
    Handle h;
    s32 bits;
    u32 flags;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        f32 dmg = fmax_s(0.0f, (f32)args[2]);

        bits = args[3];
        flags = (bits & 1) << 26;
        if (bits & 2) flags |= 0x08000000;
        if (bits & 4) flags |= 0x10000000;
        if (bits & 8) flags |= 0x20000000;
        if (bits & 16) flags |= 0x40000000;
        FUN_00259900(h.p, flags, dmg, fclamp((f32)args[4], 0.0f, 100.0f) * 12.0f,
                     fclamp((f32)args[5], 0.0f, 360.0f), (f32)args[6], (f32)args[7]);
    }
    return 0;
}
