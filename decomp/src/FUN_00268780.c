/* FUN_00268780: grava o estado do objeto (id, fracao de animacao, flag) num buffer e devolve
 * o numero de bytes escritos. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;
typedef struct { s16 delta; s16 index; u8 *(*fn)(void *); } VPtr;

static inline Obj *vobj(Obj *o, s32 off) {
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 off) {
    VInt *e = (VInt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vflt(Obj *o, s32 off) {
    VFlt *e = (VFlt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline u8 *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

s32 TileActor_v28(Obj *self, s32 *buf) {
    s32 *start = buf;
    f32 a;
    *buf++ = vint(vobj(self, 0x138), 0x40);
    a = vflt(vobj(self, 0x148), 0x58);
    *(f32 *)buf++ = a / vflt(vobj(self, 0x148), 0x48);
    *buf++ = vptr(vobj(vobj(self, 0x120), 0x38), 0x50)[0x10];
    return (u8 *)buf - (u8 *)start;
}
