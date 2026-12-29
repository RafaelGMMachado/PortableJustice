#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct State {
    s32 f0;             /* 0x00 */
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;            /* 0x1C */
    f32 f20;            /* 0x20 */
} State;

typedef struct Handle {
    s32 *obj;
} Handle;

extern State D_004D5B00;
extern s8 D_003D1BF8[];
extern s8 D_003D1C08[];
extern void FUN_00182200(void);
extern void task_add(void (*)(void), s32, s8 *, s32);
extern void list_free_all(Handle *);
extern void FUN_00183dd8(void);
extern void task_runObjects(void);
extern void task_drawObjects(void);

static inline void state_init(State *s) {
    s->f0 = 0;
    s->f8 = 0xFF;
    s->fC = 0xFF;
    s->f1C = -1.0f;
    s->f4 = 0;
    s->f10 = 0;
    s->f14 = 0;
    s->f18 = 0;
    s->f20 = 1.0f;
}

void FUN_00181be0(void) {
    Handle h;

    state_init(&D_004D5B00);
    FUN_00182200();
    task_add(task_runObjects, 10, D_003D1BF8, 0);
    task_add(task_drawObjects, 21, D_003D1C08, 1);
    h.obj = 0;
    list_free_all(&h);
    FUN_00183dd8();
}
