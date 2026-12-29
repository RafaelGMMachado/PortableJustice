#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_001e5868: estado de ataque do controlador: pede a animação conforme o tempo e a altura. */

asm(".extern D_003F736C, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Golpe {
    char p0[0xC];
    VE *vt;                 /* 0x00C */
} Golpe;

typedef struct Ator {
    VE *vt;                 /* 0x000 */
    s16 id;                 /* 0x004 */
    char p6[0x362];
    s32 i368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x1F4];
    s32 i5D4;               /* 0x5D4 */
    char p5D8[0x154];
    Golpe *golpes[22];      /* 0x72C */
    s32 atual;              /* 0x784 */
    s32 i788;
    s32 proximo;            /* 0x78C */
} Ator;

typedef struct Ctrl {
    char p0[0x6C];
    Obj sub;                /* 0x06C */
    char p70[0xEC];
    s32 estado;             /* 0x15C */
    s32 i160;
    s32 tempo;              /* 0x164 */
    char p168[0x8C];
    s16 h1F4;               /* 0x1F4 */
} Ctrl;

typedef struct Self {
    Ator *ator;             /* 0x00 */
    char p4[0x14];
    Ctrl *ctrl;             /* 0x18 */
} Self;

extern s32 D_003F7368;
extern s32 D_003F736C;
extern s8 D_003F758D;

extern Obj *FUN_001e1390(Ctrl *);
extern s64 actor_get_flags(Obj *);
extern s32 FUN_001cca60(Ator *);
extern void FUN_001df2f0(Ctrl *, s32);
extern s32 FUN_001e0228(Ctrl *, s32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern f32 world_ground_height(s32, V3 *, f32);
extern s32 FUN_001cd490(s32);

#define THIS(o, n) ((char *)(o) + (o)->vt[n].d)

static inline V3 *posicao(Ator *a)
{
    return ((V3 *(*)(void *))a->vt[1].f)(THIS(a, 1));
}

static inline void pede(Ator *a, s32 anim)
{
    Golpe *g = a->golpes[a->atual];

    if (((s32 (*)(void *, s32))g->vt[5].f)(THIS(g, 5), anim))
        a->proximo = anim;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void direcao(V3 *d, Ator *a)
{
    f32 cx = FUN_00142c98(a->id);
    f32 sy = FUN_00142d50(a->id);

    v3_set(d, cx, sy, 0.0f);
}

static inline Obj *corpo(Ator *a)
{
    return ((Obj *(*)(void *))a->vt[39].f)(THIS(a, 39));
}

void FUN_001e5868(Self *self, s32 prox, void *arg2)
{
    if (self->ctrl->estado == 2 && FUN_001e1390(self->ctrl)
        && !(actor_get_flags(FUN_001e1390(self->ctrl)) & ((s64)1 << 34))) {
        s32 r = FUN_001cca60(self->ator);

        if (r != 0) {
            if (r == 1)
                pede(self->ator, 13);
            else
                pede(self->ator, 14);
            FUN_001df2f0(self->ctrl, 0);
            return;
        }
    }
    if (FUN_001e0228(self->ctrl, 30) && D_003F736C - self->ctrl->tempo < 2) {
        s32 alto;
        Obj *o;
        V3 p;
        V3 alvo;
        V3 off;
        V3 dir;

        if (self->ator->f3DC == 0 && !D_003F758D) {
            Ator *a;
            f32 raio;

            p = *posicao(self->ator);
            a = self->ator;
            raio = ((f32 (*)(void *))a->vt[5].f)(THIS(a, 5));
            if (FUN_001b6210(D_003F7368, &p, 8, raio) != 0.0f)
                return;
        }
        alto = 0;
        o = FUN_001e1390(self->ctrl);
        if (o) {
            if (((f32 (*)(void *))o->vt[7].f)(THIS(o, 7)) >= 64.0f)
                alto = 1;
        } else {
            V3 *pos = posicao(self->ator);
            f32 h;
            Obj *b;

            direcao(&dir, self->ator);
            v3_set(&off, dir.x * 12.0f, dir.y * 12.0f, dir.z);
            v3_set(&alvo, pos->x + off.x, pos->y + off.y, pos->z + off.z);
            h = world_ground_height(D_003F7368, &alvo, 12.0f);
            b = corpo(self->ator);
            if (h - ((f32 (*)(void *))b->vt[16].f)(THIS(b, 16)) >= 64.0f)
                alto = 1;
        }
        if (self->ator->f3DC == 0) {
            pede(self->ator, 6);
            self->ator->i5D4 = 0;
            if (alto)
                FUN_001df2f0(self->ctrl, 5);
            self->ctrl->h1F4 = 90;
        } else if (FUN_001cd490(self->ator->i368)) {
            pede(self->ator, 10);
            self->ctrl->h1F4 = 90;
        }
    } else if (FUN_001e0228(self->ctrl, 60)) {
        if (self->ctrl->estado != 4) {
            Obj *sub;

            FUN_001df2f0(self->ctrl, 4);
            sub = &self->ctrl->sub;
            ((void (*)(void *, void *))sub->vt[7].f)(THIS(sub, 7), arg2);
        } else {
            Ator *a = self->ator;
            Obj *x = ((Obj *(*)(void *))a->vt[36].f)(THIS(a, 36));
            Obj *y = ((Obj *(*)(void *))x->vt[12].f)(THIS(x, 12));

            ((void (*)(void *))y->vt[2].f)(THIS(y, 2));
            FUN_001df2f0(self->ctrl, prox);
        }
    }
}
