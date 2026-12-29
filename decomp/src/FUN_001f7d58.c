/* Desenha um modelo em cada ponto do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[9]; V3 pos; } Mtx;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; s32 f4; s32 f8; s32 alive; } Obj;
typedef struct Self {
    s32 count;      /* 0x000 */
    s32 bone;       /* 0x004 */
    s32 f8;
    f32 scale;      /* 0x00C */
    char pad10[0x124];
    Obj *owner;     /* 0x134: handle */
    void *model;    /* 0x138 */
    void *tex;      /* 0x13C */
} Self;

extern void *handle_target(void *);
extern Mtx FUN_00189318(void *, s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00142388(Mtx *, f32, f32, f32);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern short FUN_001f8188(void *, s32);
extern f32 FUN_001f8138(void *, s32);
extern void FUN_00142168(Mtx *, f32, f32, f32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mtx *, void *, s32, s32, s32);

static inline s32 h_null(Obj **h)
{
    s32 r = 0;

    if (*h == 0 || (*h)->alive == 0)
        r = 1;
    return r;
}

static inline V3 *pos(Obj *o)
{
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_001f7d58(Self *self)
{
    Mtx m;
    s32 i;

    if (h_null(&self->owner))
        return;
    lib_memset(&m, 0, sizeof(Mtx));
    {
        Mtx base = FUN_00189318(handle_target(&self->owner), self->bone);

        for (i = 0; i < self->count; i++) {
            FUN_00140fb0(&m);
            FUN_00142388(&m, 1.0f, self->scale, self->scale);
            FUN_00141bf0(&m, 2, FUN_001f8188(self, i));
            FUN_00142168(&m, FUN_001f8138(self, i), 0.0f, 0.0f);
            FUN_00141618(&m, &m, &base);
            {
                V3 p = *pos(handle_target(&self->owner));

                gs_send_registers(self->model, self->tex, 1, BYREF_ARG(p), &m, 0, -1, 0, 0);
            }
        }
    }
}
