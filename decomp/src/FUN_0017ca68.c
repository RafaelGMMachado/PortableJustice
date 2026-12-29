#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_0017ca68: construtor; guarda o tamanho como std::max(a2, 4) e monta o nome do objeto com FUN_00375c20.
   Nomes sao hipoteses. */

extern char D_003B6728[];
extern char D_003F7CE0[];
extern void lib_snprintf(void *, s32, void *, s32, void *);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 size;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    char name[31];
    s8 f43;
    void *vt;
} Self;

static inline u32 *umax(u32 *x, u32 *lo)
{
    return *lo < *x ? x : lo;
}

static inline u32 maxu(u32 lo, u32 x)
{
    return *umax(&x, &lo);
}

Self *MemPool_construct(Self *self, s32 a1, u32 a2, s32 a3, s32 t0)
{
    self->vt = D_003B6728;
    self->f8 = a3;
    self->f0 = 0;
    self->f4 = 0;
    self->f18 = 0;
    self->f14 = -1;
    self->f1c = 0;
    self->f20 = 0;
    self->f10 = t0;
    self->size = maxu(4, a2);
    lib_snprintf(self->name, 31, D_003F7CE0, a1, self);
    self->f43 = 0;
    return self;
}
