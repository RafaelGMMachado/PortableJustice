#include "../include/function_names.h"
typedef signed short s16;
typedef int s32;

/* Mesmo layout da FUN_002a4920 (handle do alvo em +0x180). */
struct Obj__FUN_002a4a90 {
    char pad000[0x180];
    void *target;       /* 0x180 (4 bytes no EE) */
    char pad184[0x8];
    s32 f18C;
    s32 f190;
    s32 active;         /* 0x194 */
    s32 f198;
    s32 f19C;
    s32 timer;          /* 0x1A0 */
    s32 arg;            /* 0x1A4 */
    s16 mode;           /* 0x1A8 */
    s16 pad1AA;
    s32 pad1AC;
    s32 f1B0;
    s32 f1B4;
};

extern char D_003E56A0[];
extern void handle_set(void **handle, void *target);
extern void FUN_002a40e0(struct Obj__FUN_002a4a90 *self, char *name, s32 n);

void FUN_002a4a90(struct Obj__FUN_002a4a90 *self, void *target, s32 arg)
{
    handle_set(&self->target, target);
    self->active = 1;
    self->mode = 1;
    self->f18C = 0;
    self->f1B0 = 0;
    self->f1B4 = 0;
    self->f198 = 0;
    FUN_002a40e0(self, D_003E56A0, 3);
    self->arg = arg;
    self->f19C = 1;
    self->f190 = 3;
    self->timer = 0;
}
