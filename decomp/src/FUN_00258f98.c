#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
struct VE { s16 d; s16 i; void *f; };
typedef V3 *(*PFV3)(void *);
typedef f32 (*PFF)(void *);
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) VCALL(PFV3, o, 0x8)
#define RAD(o) VCALL(PFF, o, 0x28)

extern f32 sqrtf(f32);

static inline f32 v3_dist(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

/* Distância entre as bordas de dois objetos (centro a centro menos os dois raios). */
f32 FUN_00258f98(void *a, void *b)
{
    f32 d = v3_dist(POS(a), POS(b));
#ifdef __mips__
    asm("" : "=f"(d) : "0"(d)); /* não gera código: separa o resultado da raiz da cópia salva */
#endif
    return d - (RAD(a) + RAD(b));
}
