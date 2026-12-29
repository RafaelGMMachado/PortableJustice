/* Atualiza os efeitos do objeto quando o alvo muda de estado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct Self {
    char *vt;
    u8 pad4[0xF0 - 4];
    s32 fF0;
    s32 fF4;
    u8 padF8[8];
    s32 f100;
} Self;

extern void FUN_0026ca18(Self *);
extern void FUN_002586b8(Self *, s32, s32);
extern s32 FUN_0026f5c8(Self *);

static inline Obj *vobj(Self *o, s32 off)
{
    VE *e = (VE *)(o->vt + off);
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 off)
{
    VE *e = (VE *)(o->vt + off);
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

void Breakable_v24(Self *self)
{
    if (self->f100 != 0) {
        if (vint(vobj(self, 0x130), 0x50)) {
            FUN_0026ca18(self);
        }
    }
    FUN_002586b8(self, 3, 3);
    if (self->fF0 != 0 && self->fF4 == 0) {
        s32 old = vint(vobj(self, 0x138), 0x70);
        s32 val;

        {
            Obj *o = vobj(self, 0x138);
            VE *e = (VE *)(o->vt + 0x78);
            char *p = (char *)o + e->delta;

            ((void (*)(void *, u8))e->fn)(p, vint(vobj(self, 0x138), 0x70) | 1);
        }
        val = FUN_0026f5c8(self);
        FUN_002586b8(self, 4, 4);
        {
            Obj *o = vobj(self, 0x138);
            VE *e = (VE *)(o->vt + 0x48);
            ((void (*)(void *, s32))e->fn)((char *)o + e->delta, val);
        }
        {
            Obj *o = vobj(self, 0x138);
            VE *e = (VE *)(o->vt + 0x78);
            ((void (*)(void *, u8))e->fn)((char *)o + e->delta, old);
        }
    }
}
