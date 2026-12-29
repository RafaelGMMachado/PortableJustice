/* FUN_00112268: desenha o modelo do objeto na posicao e orientacao atuais e, se ativo,
 * roda a atualizacao extra. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    char p4[0x84];
    s8 active;              /* 0x088 */
    char p89[0xF];
    f32 rate;               /* 0x098 */
    char p9C[0x40];
    char color[4];          /* 0x0DC */
    s8 tinted;              /* 0x0E0 */
} Obj;

typedef Actor *(*ObjFn)(void *);
typedef void *(*PtrFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s16 (*AngFn)(void *);
typedef f32 (*FloatFn)(void *);

extern void *lib_memset(void *dst, s32 c, s32 n);
extern void FUN_001430c8(Mat *m, BYREF(V3) pos, s16 angle, f32 scale);
extern void gs_send_registers(void *model, void *tex, s32 a2, BYREF(V3) pos, Mat *m, void *color, s32 layer, s32 t3, s32 st);
extern void FUN_001124c0(Obj *self);

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V3 get_pos(Obj *o) {
    VE *e = VENT(o, 1);
    return *((PosFn)e->f)(THIS(o, e));
}

static inline Actor *get_anim(Obj *o) {
    VE *e = VENT(o, 39);
    return ((ObjFn)e->f)(THIS(o, e));
}

static inline void *anim_get(Actor *a, s32 n) {
    VE *e = VENT(a, n);
    return ((PtrFn)e->f)(THIS(a, e));
}

static inline V3 *pos_ptr(Obj *o) {
    VE *e = VENT(o, 1);
    return ((PosFn)e->f)(THIS(o, e));
}

void CheckPoint_v24(Obj *self) {
    Mat m;
    V3 pos;
    Mat *pm = &m;

    lib_memset(pm, 0, sizeof(m));
    {
        V3 *src = pos_ptr(self);
        V3 *dst = &pos;
        *dst = *src;
    }
    {
        VE *e = VENT(self, 3);
        s16 angle = ((AngFn)e->f)(THIS(self, e));
        VE *g = VENT(self, 15);

        FUN_001430c8(pm, BYREF_ARG(pos), angle, ((FloatFn)g->f)(THIS(self, g)));
    }
    if (self->tinted == 0) {
        void *model = anim_get(get_anim(self), 2);
        void *tex = anim_get(get_anim(self), 4);

        pos = get_pos(self);
        gs_send_registers(model, tex, 1, BYREF_ARG(pos), pm, 0, -1, 0, 0);
    } else {
        void *model = anim_get(get_anim(self), 2);
        void *tex = anim_get(get_anim(self), 4);

        pos = get_pos(self);
        gs_send_registers(model, tex, 1, BYREF_ARG(pos), pm, self->color, -1, 0, 0);
    }
    if (self->active != 0 && self->rate > 0.0f) {
        FUN_001124c0(self);
    }
}
