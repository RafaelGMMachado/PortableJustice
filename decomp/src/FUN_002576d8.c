/* Soma um delta RGBA na cor do objeto, com cada canal preso em 0..255. Nomes sao hipoteses. */
#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };
typedef struct { struct VE *vt; } Obj;
typedef u32 (*GetC)(void *);
typedef void (*SetC)(void *, u32);

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

static inline s32 clamp(s32 lo, s32 x, s32 hi)
{
    return *imin(imax(&lo, &x), &hi);
}

static inline u32 get_color(Obj *o)
{
    struct VE *e = &o->vt[10];
    return ((GetC)e->f)((char *)o + e->d);
}

static inline void set_color(Obj *o, u32 c)
{
    struct VE *e = &o->vt[11];
    /* *&: leitura fora de struct, para esperar os stores do clamp na pilha, como no jogo */
    ((SetC)*&e->f)((char *)o + *&e->d, c);
}

void FUN_002576d8(Obj *self, s32 dr, s32 dg, s32 db, s32 da)
{
    u32 c = get_color(self);
    s32 r = clamp(0, (c & 0xFF) + dr, 255);
    s32 g = clamp(0, ((c >> 8) & 0xFF) + dg, 255);
    s32 b = clamp(0, ((c >> 16) & 0xFF) + db, 255);
    s32 a = clamp(0, (c >> 24) + da, 255);

    set_color(self, r | (g << 8) | (b << 16) | (a << 24));
}
