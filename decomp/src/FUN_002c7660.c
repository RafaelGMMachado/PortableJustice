/* FUN_002c7660: define o destino e reinicia a animacao. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { u8 p0[0x4A4]; V3 goal; u8 p4B0[0x114]; s32 timer; } Obj;

extern char D_003E6CF8[];
extern void FUN_002cb640(Obj *, V3 *, f32);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_002c5898(Obj *, s32);

void FUN_002c7660(Obj *self, V3 *p) {
    self->goal = *p;
    FUN_002cb640(self, &self->goal, 100.0f);
    self->timer = 0;
    FUN_002cae10(self, D_003E6CF8);
    FUN_002c5898(self, 8);
}
