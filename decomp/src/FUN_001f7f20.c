/* Direção de um ponto do emissor (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"


typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[9]; V3 pos; } Mtx;

extern void *handle_target(void *);
extern Mtx FUN_00189318(void *, s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern short FUN_001f8188(void *, s32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_001427d0(V3 *, Mtx *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void mtx_zero(Mtx *m) { lib_memset(m, 0, sizeof(Mtx)); }

V3 *FUN_001f7f20(V3 *out, char *self, s32 i)
{
    s32 n;
    s32 k = -1;
    s32 c;
    Mtx base;
    Mtx m;
    V3 down;
    Mtx *p;

    /* n = i > -1 ? i : 0; os asm vazios não geram código: só fixam a alocação de registradores */
#ifdef __mips__
    asm("" : "=r"(n) : "0"(0), "r"(self), "r"(self), "r"(self));
#else
    n = 0;
#endif
    c = k < i;
    asm("" : "=r"(c) : "0"(c));
    if (c) n = i;
    base = FUN_00189318(handle_target(self + 0x134), *(s32 *)(self + 4));
    mtx_zero(&m);
    p = &m;
    asm("" : "=r"(p) : "0"(p));
    FUN_00140fb0(p);
    FUN_00141bf0(p, 2, FUN_001f8188(self, n));
    FUN_00141618(p, p, &base);
    v3_set(&down, 0.0f, -1.0f, 0.0f);
    FUN_001427d0(&down, p, &down);
    *out = down;
    return out;
}
