#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7EBC, 4");
asm(".extern D_003F7EC0, 4");
asm(".extern D_003F7EC4, 4");

typedef struct Point { s32 x, y; } Point;

typedef struct Grid {
    char pad[0x30];
    s32 width;              /* 0x30 */
} Grid;

typedef struct Agent {
    Point start;            /* 0x00 */
    Point goal;             /* 0x08 */
    s32 from;               /* 0x10 */
    s32 to;                 /* 0x14 */
    s32 f18;
    s16 limit;              /* 0x1C */
    u8 mode;                /* 0x1E */
    s32 blocked;            /* 0x20 */
    s32 f24;
    s32 f28;
    void *list;             /* 0x2C */
    s32 f30;
    void *head;             /* 0x34 */
} Agent;

extern char D_00667880[];
extern struct { Grid *p; } D_003F7368;
extern s32 D_003F7EBC;
extern s32 D_003F7EC0;
extern s32 D_003F7EC4;
extern void scratchpad_load(void *pool);
extern void scratchpad_save(void *pool);
extern void FUN_00193738(Agent *self);
extern void FUN_00192a10(Agent *self);
extern s32 FUN_00192d98(Agent *self);

static inline s32 cells(f32 radius)
{
    return (s32)((radius + radius + 0.0f) / 24.0f) + 1;
}

static inline void to_xy(s32 cell, s32 *x, s32 *y)
{
    s32 w = D_003F7368.p->width;

    *x = cell % w;
    *y = cell / w;
}

s32 FUN_00192c28(Agent *self, s32 from, s32 to, s16 limit, u8 mode, f32 radius, f32 margin)
{
    s32 r;
    s32 half;
    s32 x1, y1, x2, y2;

    self->blocked = 0;
    self->list = 0;
    self->limit = limit;
    self->mode = mode;
    scratchpad_load(D_00667880);
    while (self->head) {
        FUN_00193738(self);
    }
    radius += 0.5f;
    D_003F7EC0 = cells(margin);
    D_003F7EBC = cells(radius);
    half = (D_003F7EBC + 1) / 2;
    D_003F7EC4 = half * half;
    self->from = from;
    self->to = to;
    to_xy(from, &x1, &y1);
    to_xy(to, &x2, &y2);
    self->start.x = x1;
    self->start.y = y1;
    self->goal.x = x2;
    self->goal.y = y2;
    FUN_00192a10(self);
    r = FUN_00192d98(self);
    scratchpad_save(D_00667880);
    return r;
}
