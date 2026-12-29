/* Hipotese: gatilho de area; liga/desliga um objeto quando um jogador entra ou sai e mostra o texto. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 d; s16 pad; s32 (*fn)(); } VE;

typedef struct Obj {
    VE *vt;                 /* 0x00 */
    char pad4[0x54];
    struct Self *owner;     /* 0x58 */
} Obj;

typedef struct Self {
    VE *vt;                 /* 0x00 */
    char pad4[0x54];
    f32 minx, miny;         /* 0x58 */
    f32 maxx, maxy;         /* 0x60 */
    char *text;             /* 0x68 */
    s32 prev[2];            /* 0x6C */
    s32 cur[2];             /* 0x74 */
    s8 ready;               /* 0x7C */
    char pad7D[3];
    s32 delay;              /* 0x80 */
    Obj *target;            /* 0x84 */
} Self;

typedef struct Player {
    char pad0[0x6C];
    void *actor;            /* 0x6C */
    char pad70[0x48];
} Player;

extern Player D_006C2D60[];
extern s32 D_003F85F8;
extern s32 D_003F85FC;
extern struct { Self *p; } D_003F7D94;
extern char D_003F84E0[];
extern char D_003F8508[];
extern char D_003F8510[8];

extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern void *TriggerParams_type(void);
extern s32 lib_type_info_equal(void *, void *);
extern s32 FUN_00188b10(Obj *, char *, s32);
extern void FUN_00185250(Obj *, s32);
extern void *level_script_get(void);
extern Obj *FUN_00380ef8(void *);
extern s32 lib_sprintf(char *, char *, ...);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

#define SHOW(msg)                                                 \
    ({                                                            \
        Obj *o_ = FUN_00380ef8(FUN_00171d90());                   \
        o_->vt[4].fn((char *)o_ + o_->vt[4].d, (msg));            \
    })

#define SHOWV(msg)                                                 \
    ({                                                            \
        Obj *o_ = FUN_00380ef8(FUN_00171d90());                   \
        ((void (*)(void *, char *))o_->vt[4].fn)((char *)o_ + o_->vt[4].d, (msg));            \
    })
void Trigger_v23(Self *self)
{
    union { Obj *list[128]; char buf[0x200]; } u;
    s32 i;

    if (!self->ready) {
        V3 a, b;
        Obj **p;

        self->ready = 1;
        v3_set(&a, self->minx, self->miny, -12000.0f);
        v3_set(&b, self->maxx, self->maxy, 12000.0f);
        FUN_00182890(&a, &b, u.list, 128);
        for (p = u.list; *p; p++) {
            if (lib_type_info_equal(((void *(*)(void))(*p)->vt->fn)(), TriggerParams_type())) {
                self->target = *p;
                (*p)->owner = self;
                break;
            }
        }
    }
    if (self->delay) {
        self->delay--;
        return;
    }
    for (i = 0; i < D_003F85F8; i++) {
        self->cur[i] = 0;
        if (D_006C2D60[i].actor) {
            if (self->vt[45].fn((char *)self + self->vt[45].d, D_006C2D60[i].actor))
                self->cur[i] = 1;
            if (self->cur[i] != self->prev[i]) {
                s32 on = self->cur[i];

                if (self->target) {
                    if (FUN_00188b10(self->target, D_003F8508, 0))
                        on = 1;
                }
                if (self->target) {
                    if (FUN_00188b10(self->target, D_003F84E0, 0))
                        on = 0;
                }
                if (self->target)
                    FUN_00185250(self->target, on);
                D_003F7D94.p = self;
                D_003F85FC = i;
                if (on) {
                    SHOWV(self->text);
                    D_003F7D94.p = 0;
                } else {
                    lib_sprintf(u.buf, D_003F8510, self->text);
                    SHOW(u.buf);
                    D_003F7D94.p = 0;
                }
                self->prev[i] = self->cur[i];
            }
        }
    }
}
