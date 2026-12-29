#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct Self {
    char p0[0x198];
    int f198;
    int f19C;
    char p1A0[0x18];
    struct V3 pos;      /* 0x1B8 */
};
extern int D_003FAC0C;
extern void SimpleAnimatedObject_v24(struct Self *);
void face_sprite_add(struct V3 *p, float h, float i, int a, int b, int c, int d, int e, short f, int g);

void TeleportingColumn_v24(struct Self *self)
{
    SimpleAnimatedObject_v24(self);
    if (self->f19C != 0 && self->f198 == 0) {
        struct V3 v;

        v = self->pos;
        face_sprite_add(&v, 10.0f, 15000.0f, 0x96, 0x32, 0xC8, 0x20, D_003FAC0C, 0, 0);
        v = self->pos;
        face_sprite_add(&v, 10.0f, 5000.0f, 0x96, 0x32, 0xC8, 0x40, D_003FAC0C, 0, 0);
    }
}
