/* No estado 0x11 consulta o controlador; depois aplica a posição pela vtable e
   repassa o objeto ligado, se houver. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; s32 (*fn)(); } VEnt;

typedef struct Ctrl {
    char pad0[0xC];
    VEnt *vt;
} Ctrl;

typedef struct Actor {
    VEnt *vt;
    char pad4[0x49C - 4];
    void *link;
    char pad4a0[0x770 - 0x4A0];
    Ctrl *ctrl;
    char pad774[0x784 - 0x774];
    s32 state;
    s32 pad788;
    s32 f78c;
} Actor;

extern void FUN_00112e30(void *);

void FUN_001cd6c0(Actor *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 *p = &pos;

    if (self->state == 0x11) {
        Ctrl *c = self->ctrl;
        VEnt *e = &c->vt[5];

        if (e->fn((char *)c + e->delta, 0) != 0) {
            self->f78c = 0;
        }
    }
    {
        VEnt *e = &self->vt[2];

        e->fn((char *)self + e->delta, p);
    }
    if (self->link != 0) {
        FUN_00112e30(self->link);
    }
}
