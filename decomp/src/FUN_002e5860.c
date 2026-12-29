/* FUN_002e5860 (boss::FlyingHead): desliga os sons 0x1300/0x1304 e liga o 0x12FC. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

typedef struct { s32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); };
typedef struct Obj {
    struct VEnt *vt;
    char pad4[0x12F8];
    s32 f12FC;
    s32 f1300;
    s32 f1304;
} Obj;

extern char D_003E8120[];
extern char D_003E8148[];

void *lump_get_entry(char *, char *, s32);
s32 FUN_001a4640(void *, V3 *, f32);
void FUN_001a36b8(s32);
void FUN_001a4038(s32);

void FUN_002e5860(Obj *self)
{
    V3 v;
    void *h;
    struct VEnt *e;
    s32 id;

    if (self->f1300 != -1) {
        FUN_001a4038(self->f1300);
        self->f1300 = -1;
    }
    if (self->f1304 != -1) {
        FUN_001a4038(self->f1304);
        self->f1304 = -1;
    }
    if (self->f12FC == -1) {
        h = lump_get_entry(D_003E8120, D_003E8148, 1);
        e = &self->vt[1];
        v = *e->fn((char *)self + e->delta);
        id = FUN_001a4640(h, &v, 1.0f);
        self->f12FC = id;
        FUN_001a36b8(id);
    }
}
