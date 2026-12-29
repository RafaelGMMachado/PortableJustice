#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Slot { char p[0x6C]; char *f6C; char q[0x48]; } Slot;

typedef struct Obj {
    char p0[0x6C];
    char sub[0xD0];     /* 0x6C */
    char *cur;          /* 0x13C */
    char *other;        /* 0x140 */
    s32 f144;
    char p1[0x10];
    s32 idx;            /* 0x158 */
    char p2[8];
    s32 f164;
    s32 f168;
    s32 f16C;
    char p3[0x80];
    s32 f1F0;
    s16 f1F4;
} Obj;

extern Slot D_006C2D60[];

extern s32 player_pad_input(s32 i);
extern void FUN_0012dff0(f32 f, char *o);
extern void func_001E02E0(Obj *o);
extern void FUN_001e0f58(Obj *o, s32 v);
extern void FUN_001df2f0(Obj *o, s32 v);
extern void list_free_all(char *h);
extern void StandardTarget_v1(char *p);
extern void StandardTarget_v5(char *p, s32 v);

void StandardPlayerBot_v1(Obj *self, s32 idx)
{
    self->idx = idx;
    self->cur = D_006C2D60[idx].f6C;
    self->other = D_006C2D60[(idx + 1) % 2].f6C;
    self->f144 = player_pad_input(idx);
    self->f164 = 0;
    if (self->cur != 0) {
        FUN_0012dff0(0.5f, self->cur);
        func_001E02E0(self);
        self->f1F0 = 0;
        FUN_001e0f58(self, 0);
        self->f16C = 0;
        self->f168 = 0x14;
        FUN_001df2f0(self, 0);
        list_free_all(self->cur + 0x1B4);
    }
    StandardTarget_v1(self->sub);
    StandardTarget_v5(self->sub, 0);
    self->f1F4 = 0;
}
