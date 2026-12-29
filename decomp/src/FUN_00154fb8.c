/* FUN_00154fb8: desenha o rotulo flutuante de um objeto projetado na tela (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; V3 *(*fn)(void *); } VPos;

typedef struct {
    char *vt;
    char pad04[0x58 - 4];
    u16 name[5];
    u16 num[17];
    s32 ox;
    s32 oy;
    char pad8C[0x90 - 0x8C];
    s32 f90;
    char pad94[4];
    s32 kind;
    s32 isNum;
    s16 alpha;
} Label;

extern s32 D_003FA9A4;
extern s32 D_003F786C;
extern s32 D_003FAC48;
asm(".extern D_003FABF8, 4");
extern void *D_003FABF8;
extern s32 D_003F7378;
extern char D_006BC830[];

extern s32 FUN_0010a8b0(void *);
extern void text_batch_begin(s32 font, s32 size, u32 color, s32 a3);
extern f32 matrix_transform_point_w(V3 *out, void *mtx, V3 *in);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern void FUN_0014efd0(s32 x, s32 y, void *text, s32 w);
extern void FUN_0014dd30(s32 x, s32 y, void *text, s32 w);
extern void text_batch_end(void);

static inline V3 *pos(void *o) { VPos *e = (VPos *)(*(char **)o + 8); return e->fn((char *)o + e->delta); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }

void FlyingText_v24(Label *self)
{
    V3 world;
    V3 scr;
    s32 x, y, hw, hh;

    if (D_003FA9A4 == 0 || D_003F786C != 0 || D_003FAC48 != 0 || FUN_0010a8b0(D_003FABF8) != 0)
        return;

    v3_set(&world, pos(self)->x, pos(self)->y, pos(self)->z + 72.0f);
    if (self->kind == 1) {
        text_batch_begin(D_003F7378, 5, (self->alpha << 24) | 0x602060, -1);
        self->ox = 5;
        world.z += 60.0f;
    } else if (self->kind == 2 && self->f90 == 0) {
        text_batch_begin(D_003F7378, 5, (self->alpha << 24) | 0x406E40, -1);
        self->ox = 5;
        world.z += 12.0f;
    } else if (self->f90 != 0) {
        text_batch_begin(D_003F7378, 5, (self->alpha << 24) | 0x8080, -1);
    } else {
        text_batch_begin(D_003F7378, 5, (self->alpha << 24) | 0x323C3C, -1);
    }
    v3_set(&scr, 0.0f, 0.0f, 0.0f);
    v3_scale(&scr, 1.0f / matrix_transform_point_w(&scr, D_006BC830, &world));
    hw = screen_width() >> 1;
    hh = FUN_0031c488() >> 1;
    x = (s32)scr.x + hw + self->ox;
    y = (s32)scr.y + hh + self->oy;
    if (x < hw)
        x += (s32)((x - hw) * -0.458000004f);
    else if (hw < x)
        x -= (s32)((x - hw) * 0.458000004f);
    if (self->isNum)
        FUN_0014efd0(x, y, self->num, 10000);
    else
        FUN_0014dd30(x, y, self->name, 10000);
    text_batch_end();
}
