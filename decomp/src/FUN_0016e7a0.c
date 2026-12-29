#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VT {
    char p0[0x30];
    s16 d30;
    s16 pad32;
    s32 (*f34)(void *);
    char p1[0x78];
    s16 dB0;
    s16 padB2;
    void (*fB4)(void *);
} VT;

typedef struct Obj {
    char p0[0x518];
    f32 f518;
    char p1[0x124];
    s32 f640;
    char p2[8];
    VT *vt;         /* 0x64C */
    char p3[0x108];
    s32 f758;
    s32 f75C;
    char p4[0x104];
    s32 f864;
} Obj;

extern void HUDMessage_v10(Obj *o);
extern s32 FUN_0016b5c0(s32 a, s32 b, s32 c);
extern void FUN_0016bcd8(Obj *o, s32 v);

void HUDBriefMessage_v10(Obj *self)
{
    s32 r;
    s32 w;

    HUDMessage_v10(self);
    if (self->f518 == 0.0f)
        self->f864 = -1;
    if (self->f640 != 1) {
        w = 0;
        if ((self->vt->f34((char *)self + self->vt->d30) ^ 2) == 0)
            w = 1;
        if (self->f758 >= 0) {
            if (self->f75C != 0) {
                r = FUN_0016b5c0(w, self->f758, 0);
                if (r == 0) {
                    if (self->vt->f34((char *)self + self->vt->d30) == 0)
                        r = FUN_0016b5c0(1, self->f758, 0);
                    if (r == 0)
                        return;
                }
                FUN_0016bcd8(self, 1);
                self->vt->fB4((char *)self + self->vt->dB0);
            }
        }
    }
}
