#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *fn; };
typedef struct { f32 x, y, z; } V3;
struct Self { char pad[0x68]; V3 pos; };
struct Mgr2 { struct VEnt *vt; char pad[0x364]; void *h; char pad2[0x418]; s32 state; };
struct Info { char pad[0x10]; s32 f10; f32 f14; f32 f18; f32 f1c; };
extern struct Mgr2 *handle_target(void *);
extern s32 FUN_001ccca8(void *);
extern struct Info *player_pad_input(void *);
typedef V3 *(*Fn0)(void *);
#define VF(o, off) (*(void **)((char *)(o)->vt + (off)))
#define VD(o, off) ((char *)(o) + *(s16 *)((char *)(o)->vt + (off) - 4))

s32 FUN_00133d80(struct Self *self)
{
    struct Mgr2 *m = handle_target((char *)self + 4);
    V3 *p = ((Fn0)VF(m, 0xC))(VD(m, 0xC));
    V3 *q = &self->pos;
    s32 diff = 0;
    s32 s;
    struct Info *info;
    if (p->x != self->pos.x || p->y != q->y || p->z != q->z)
        diff = 1;
    if (diff)
        return 1;
    s = 0;
    if (m->state != 0 || FUN_001ccca8(m->h) == 0)
        s = 1;
    if (s)
        return 1;
    info = player_pad_input(m->h);
    if (info->f18 * info->f18 + info->f1c * info->f1c > 0.0001f || info->f10)
        return 1;
    return 0;
}
