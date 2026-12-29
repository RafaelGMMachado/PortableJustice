#include "../include/function_names.h"
typedef int s32;
typedef float f32;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    char pad0[0x10];
    s32 count;
    char pad14[0x20 - 0x14];
    s32 a;
    s32 b;
    V3 pts[4];
    char pad58[0x7C - 0x58];
    V3 cur;
} Self;

extern void gs_send_registers(s32, s32, s32, V3 *, char *, s32, s32, s32, s32);

/* Emite um efeito em cada ponto da lista, guardando o ultimo em cur. */
void TheKeyStateMakePortal_v4(Self *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        V3 t;

        self->cur.x = self->pts[i].x;
        self->cur.y = self->pts[i].y;
        self->cur.z = self->pts[i].z;
        t = *(i + self->pts);
        gs_send_registers(self->a, self->b, 1, &t, (char *)self + 0x58, 0, -1, 0, 0);
    }
}
