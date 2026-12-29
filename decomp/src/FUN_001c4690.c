#include "../include/common.h"

struct R { char p[0xC]; f32 fC, f10, f14, f18; char q[0xB8 - 0x1C]; };
typedef struct { char p[0x368]; s32 player; char p36C[0x3C4 - 0x36C]; s16 f3C4; char p3C6[12]; s16 f3D2; char p3D4[4]; s16 f3D8; } Obj;
extern struct R D_006C2D60[];
extern u8 D_004C0120[];
extern s32 FUN_00111728(void *);
extern void FUN_001c87a0(s32, s32);
extern void FUN_001cd850(void *, s32);

/* Gasta energia do herói e dispara as falas de energia baixa. */
void FUN_001c4690(Obj *self, f32 cost)
{
    struct R *r;
    s32 said;
    if (FUN_00111728(D_004C0120))
        return;
    r = &D_006C2D60[self->player];
    r->f14 = r->fC;
    r->f18 = cost;
    r->fC = r->fC - cost;
    self->f3D8 = 30;
    if (FUN_00111728(D_004C0120)) {
        r->f14 = r->fC = r->f10;
        r->f18 = 0;
        self->f3D8 = 0;
    }
    said = 0;
    if (self->f3D2 == 0 && r->fC > r->f10 * 0.22f && r->fC < r->f10 * 0.25f) {
        FUN_001c87a0(self->player, 4);
        self->f3D2 = 3600;
        said = 1;
    }
    if (!said && r->fC < r->f10 * 0.2f)
        FUN_001cd850(self, 2);
    self->f3C4 = 0;
}
