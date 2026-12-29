/* FUN_002aea18: desenho de um objeto: monta a matriz (posicao e duas rotacoes) e emite o
 * modelo com a cor padrao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Self {
    VE *vt;          /* 0x00 */
    char p4[0xB0];
    s16 yaw;         /* 0xB4 */
    char pB6[0xA];
    s64 frame;       /* 0xC0 */
    char pC8[0xC];
    void *anim;      /* 0xD4 */
    void *tex;       /* 0xD8 */
} Self;

typedef V3 *(*GetPos)(void *);
typedef s32 (*GetAngle)(void *);

extern C4 D_003F9998[];

extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00142168(Mat34 *, f32, f32, f32);
extern void FUN_00141bf0(Mat34 *, s32, s32);
extern void FUN_00172608(C4 *);
extern void FUN_00172710(void);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s64, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, int, s32, s32);
#endif
extern void FUN_00172898(void);

static inline V3 *get_pos(Self *self) {
    VE *e = &self->vt[1];

    return ((GetPos)e->fn)((char *)self + e->delta);
}

static inline s32 get_roll(Self *self) {
    VE *e = &self->vt[3];

    return ((GetAngle)e->fn)((char *)self + e->delta);
}

void Meteor_v24(Self *self)
{
    Mat34 mtx;
    Mat34 *m = &mtx;
    C4 col;
    V3 pos;

    lib_memset(m, 0, sizeof(mtx));
    col = D_003F9998[0];
    pos = *get_pos(self);
    FUN_00172608(&col);
    FUN_00172710();
    FUN_00140fb0(m);
    FUN_00142168(m, pos.x, pos.y, pos.z);
    FUN_00141bf0(m, 2, get_roll(self));
    FUN_00141bf0(m, 0, self->yaw);
    gs_send_registers(self->anim, self->tex, 0, &pos, m, 0, self->frame, 0, 0);
    FUN_00172898();
}
