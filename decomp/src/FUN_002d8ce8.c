/* FUN_002d8ce8: desenho de um objeto animado: atualiza a matriz e emite o modelo com a
 * textura e o quadro atuais na posicao do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; s64 (*fn)(void *); } VLong;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;

typedef struct Self {
    Obj base;
    char pad4[0x114];
    char mtx[0x48];
    char f160[4];
} Self;

extern void FUN_00259510(Self *, void *);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3 *, void *, void *, s64, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, V3 *, void *, void *, int, s32, s32);
#endif

static inline Obj *vobj(Obj *o, s32 off) {
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline s64 vlong(Obj *o, s32 off) {
    VLong *e = (VLong *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

void boss_SparkPlug_v24(Self *self) {
    void *anim;
    void *tex;
    V3 pos;

    FUN_00259510(self, self->mtx);
    anim = vptr(vobj(&self->base, 0x138), 0x10);
    tex = vptr(vobj(&self->base, 0x138), 0x20);
    pos = *vpos(&self->base, 8);
    gs_send_registers(anim, tex, 0, &pos, self->mtx, self->f160, vlong(vobj(&self->base, 0x138), 0x30), 0, 0);
}
