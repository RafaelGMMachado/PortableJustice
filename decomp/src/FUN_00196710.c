/* Destrutor de um cronometro: registra o tempo decorrido (com volta do contador) e libera. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    unsigned char pad00[0x84];
    f32 start;                  /* 0x84 */
    const void *vtbl;           /* 0x88 */
} Self;

extern const char D_003B7038[];
extern char D_003D2230[];
extern char D_003D2270[];
extern f32 FUN_0031c6e8(void);
extern f64 lib_fptodp(f32 value);      /* float -> double */
extern void debug_print(s32 level, const char *fmt, ...);
extern void FUN_0017c7e8(void *p);

void AutoTimer_destroy(Self *self, s32 flags)
{
    f32 now, dt;

    self->vtbl = D_003B7038;
    now = FUN_0031c6e8();
    dt = now - self->start;
    if (now < self->start) {
        debug_print(2, D_003D2230, lib_fptodp(dt));
        dt = now + (4294967296.0f - self->start);
    }
    debug_print(2, D_003D2270, self, lib_fptodp(dt));
    if (flags & 1)
        FUN_0017c7e8(self);
}
