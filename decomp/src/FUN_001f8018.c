#include "../include/function_names.h"
#include "../include/common.h"

/* Monta a matriz de um ponto do objeto e devolve posicao e direcao. O asm vazio
 * separa o &m do memset do &m guardado em p. Nomes sao hipoteses. */

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[9]; V3 pos; } Mtx;

extern void *handle_target(void *);
extern Mtx FUN_00189318(void *, s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern short FUN_001f8188(void *, s32);
extern f32 FUN_001f8138(void *, s32);
extern void FUN_00142168(Mtx *, f32, f32, f32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_001427d0(V3 *, Mtx *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_001f8018(char *self, s32 a1, V3 *pos, V3 *dir)
{
    Mtx base = FUN_00189318(handle_target(self + 0x134), *(s32 *)(self + 4));
    Mtx m;
    V3 down;
    Mtx *p;
    Mtx *q;
    s32 n;

    q = &m;
    n = sizeof(Mtx);
    asm("" : "=r"(q), "=r"(n) : "0"(q), "1"(n));
    lib_memset(q, 0, n);
    p = &m;
    FUN_00140fb0(p);
    FUN_00141bf0(p, 2, FUN_001f8188(self, a1));
    FUN_00142168(p, 0.0f, FUN_001f8138(self, a1), 0.0f);
    FUN_00141618(p, p, &base);
    if (pos)
    {
        pos->x = m.pos.x;
        pos->y = m.pos.y;
        pos->z = m.pos.z;
    }
    if (dir) {
        v3_set(&down, 0.0f, -1.0f, 0.0f);
        FUN_001427d0(dir, p, &down);
    }
}
