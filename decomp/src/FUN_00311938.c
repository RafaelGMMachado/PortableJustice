/* boss::Doomsday: troca de fase conforme a mensagem (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Arm {
    char pad0[0x60];
    s32 f60;
    s32 f64;
    s32 f68;
} Arm;

typedef struct Boss {
    char pad0[0x60];
    Handle arm;      /* 0x60 */
    char pad64[0xB8 - 0x64];
    s32 fB8;
    s32 fBC;
} Boss;

typedef struct Self {
    s64 state;       /* 0x00 */
    s32 f8;
    s32 padC;
    s32 f10;
    s32 f14;
    char pad18[8];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    char pad30[4];
    Handle boss;     /* 0x34 */
    char pad38[0x14];
    void *part[12];  /* 0x4C */
    Handle c;        /* 0x7C */
    Handle a;        /* 0x80 */
    Handle b;        /* 0x84 */
    char pad88[0x54];
    s32 sound;       /* 0xDC */
    void *loop;      /* 0xE0 */
} Self;

extern void *handle_target(Handle *);
extern void FUN_003116d0(Self *, s32, s32);

static inline void set_anim(Obj *o, s32 v)
{
    VEnt *e = &o->vt[34];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

asm(".extern D_003F9E10, 4");
asm(".extern D_003F9E28, 4");
extern s32 D_003F9E10;
extern s32 D_003F9E28;

extern void FUN_0030fdf8(Boss *);
extern void FUN_00311b98(Self *);
extern void FUN_00311d40(Self *);

void FUN_00311938(Self *self, s32 msg)
{
    Obj *o;

    if (msg == -1) {
        if (self->f8 != 0) {
            if (++D_003F9E28 == 2) {
                D_003F9E28 = 0;
                FUN_00311d40(self);
                FUN_003116d0(self, 1, 1);
            }
        }
    } else if (msg == 0) {
        if (self->f8 != 0) {
            FUN_00311d40(self);
            FUN_003116d0(self, 1, 1);
        } else {
            FUN_00311b98(self);
            FUN_003116d0(self, 0, 1);
        }
    } else if (msg == 1) {
        Boss *boss;
        Arm *arm;

        o = handle_target(&self->b);
        set_anim(o, -1);
        o = handle_target(&self->a);
        set_anim(o, -1);
        o = handle_target(&self->c);
        set_anim(o, -1);
        self->state = 4;
        FUN_003116d0(self, 2, 1);
        self->f24 = 0;
        boss = handle_target(&self->boss);
        arm = handle_target(&boss->arm);
        arm->f60 = 0;
        arm->f64 = 0;
        arm->f68 = 1;
        boss->fB8 = 0;
        boss->fBC = 0;
    } else if (msg == 2) {
        if (self->f10 == 0) {
            o = handle_target(&self->a);
        set_anim(o, -1);
            o = handle_target(&self->b);
        set_anim(o, -1);
            o = handle_target(&self->c);
        set_anim(o, 1);
            FUN_0030fdf8(handle_target(&self->boss));
            self->state = 8;
            FUN_003116d0(self, 3, 1);
            if (self->f14 == 0) {
                if (self->f28 == D_003F9E10) {
                    FUN_003116d0(self, 6, 0);
                    self->f28 = 0;
                    D_003F9E10 = 3;
                }
                self->f28++;
            }
        }
    }
    if (msg != -1)
        D_003F9E28 = 0;
}
