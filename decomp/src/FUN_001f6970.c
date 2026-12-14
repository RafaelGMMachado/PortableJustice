/* FUN_001f6970: fabrica por tipo: cria o objeto do tipo pedido (cor propria) e devolve o ponteiro, ou 0. */
#include "../include/common.h"

extern void *FUN_0017c778(s32 size);
extern void *FUN_001f5fc0(void *mem, void *owner, u32 color, f32 rate, s32 a, s32 b, s32 c, s32 d);
extern void *FUN_001f6468(void *mem, void *owner);

static inline void *make(void *owner, u32 color) {
    return FUN_001f5fc0(FUN_0017c778(0x34), owner, color, 0.3f, 8, 0x20, 1, 1);
}

void *FUN_001f6970(void *self, u32 kind) {
    void *r = 0;

    switch (kind) {
    case 0:
        r = make(self, 0x083232FF);
        break;
    case 2:
        r = make(self, 0x08FF4628);
        break;
    case 3:
        r = make(self, 0x0828C8FF);
        break;
    case 5:
    case 7:
    case 8:
        r = FUN_001f6468(FUN_0017c778(0x78), self);
        break;
    case 4:
        r = make(self, 0x0828C8FF);
        break;
    case 6:
        r = make(self, 0x0828C8FF);
        break;
    case 1:
        r = make(self, 0x089632C8);
        break;
    case 9:
        r = make(self, 0x0832FA32);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        r = make(self, 0x0827BCED);
        break;
    }
    return r;
}
