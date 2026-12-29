#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Chefe {
    VE *vt;
    u8 _4[0x484];
    s32 f488;       /* 0x488 */
    s32 f48C;       /* 0x48C */
    s32 f490;       /* 0x490 */
    s32 preso;      /* 0x494 */
    s32 f498;       /* 0x498 */
    u8 _49C[0xC];
    s32 furia;      /* 0x4A8 */
    s32 _4AC;
    s32 estado;     /* 0x4B0 */
    s32 fase;       /* 0x4B4 */
    s32 quadros;    /* 0x4B8 */
    u8 _4BC[0xC];
    s32 piso;       /* 0x4C8 */
    f32 dano;       /* 0x4CC */
    u8 _4D0[0x10];
    u8 efeitos[4];  /* 0x4E0 */
} Chefe;

typedef struct Jogador {
    u8 _0[0x6C];
    void *ator;     /* 0x6C */
    u8 _70[0x48];
} Jogador;

typedef struct Aviso {
    Chefe *quem;    /* 0x00 */
    f32 valor;      /* 0x04 */
    V3 v;           /* 0x08 */
    s16 h;          /* 0x14 */
    s32 i;          /* 0x18 */
} Aviso;

extern Jogador D_006C2D60[];
asm(".extern D_003F9E38, 4");
extern f32 D_003F9E38;
extern s32 D_003F9E3C;

extern void FUN_003130b0(Chefe *);
extern void FUN_00311748(void *);
extern s32 FUN_002cb710(f32);
extern void *EffectIceCube_type(void);
extern s64 actor_get_flags(void *);
extern void FUN_00313ef8(Chefe *);
extern void FUN_00313958(Chefe *);
extern f32 FUN_002cb830(Chefe *);
extern void FUN_00313fe8(Chefe *);
extern void FUN_00314f10(Chefe *);
extern s32 FUN_002cc2a0(Chefe *);
extern void FUN_00313d40(Chefe *);
extern void FUN_00313a38(Chefe *);
extern void FUN_00313f98(Chefe *);
extern void FUN_00315018(Chefe *);
extern void FUN_00315110(Chefe *);
extern void FUN_00314038(Chefe *);
extern void FUN_00314480(Chefe *);
extern void FUN_00315a20(Chefe *);
extern void FUN_00316078(Chefe *);
extern void FUN_00315190(Chefe *);
extern void FUN_003154b8(Chefe *);
extern void FUN_00313d88(Chefe *);
extern void FUN_00313ec0(Chefe *);
extern void FUN_00312728(void *);
extern void FUN_00258758(Chefe *, Aviso *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline Obj *vida(Chefe *c)
{
    VE *e = &c->vt[41];
    return ((Obj *(*)(void *))e->fn)((char *)c + e->delta);
}

static inline f32 atual(Obj *o)
{
    VE *e = &o->vt[11];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 maximo(Obj *o)
{
    VE *e = &o->vt[9];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void define(Obj *o, f32 v)
{
    VE *e = &o->vt[10];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline Obj *lista(Chefe *c)
{
    VE *e = &c->vt[42];
    return ((Obj *(*)(void *))e->fn)((char *)c + e->delta);
}

static inline void *procura(Obj *o)
{
    VE *e = &o->vt[4];
    char *t = (char *)o + e->delta;

    return ((void *(*)(void *, void *))e->fn)(t, EffectIceCube_type());
}

static inline void aviso_init(Aviso *a, Chefe *quem, f32 valor)
{
    a->quem = quem;
    a->valor = valor;
    v3_set(&a->v, 0.0f, 0.0f, 0.0f);
    a->h = 0;
    a->i = 0;
}

/* Atualizacao por quadro do chefe (hipotese). */
void boss_Doomsday_v23(Chefe *self)
{
    if (self->f488) {
        D_003F9E3C = 0;
        FUN_003130b0(self);
    }
    FUN_00311748(self->efeitos);
    if (self->preso) {
        if (FUN_002cb710(1.0f)) {
            if (!procura(lista(self))) {
                self->preso = 0;
            }
        }
    } else {
        self->quadros++;
        if ((actor_get_flags(self) & 0x800000) || atual(vida(self)) <= 0.0f) {
            if (self->estado != 2) {
                FUN_00313ef8(self);
            }
        } else {
            {
                Jogador *j = D_006C2D60;

                if ((actor_get_flags(j[0].ator) & 0x800000) && (actor_get_flags(j[1].ator) & 0x800000)) {
                    FUN_00313958(self);
                }
            }
            if (FUN_002cb710(0.25f)) {
                f32 v = atual(vida(self));

                if (v < maximo(vida(self))) {
                    if ((f32)self->piso < v) {
                        define(vida(self), v + 3.0f);
                    } else {
                        define(vida(self), v + 10.0f);
                    }
                }
            }
            if (!self->furia && FUN_002cb830(self) <= 0.75f && !self->f48C && !self->f498) {
                self->dano = 0.0f;
                self->furia = 1;
                FUN_00313fe8(self);
                return;
            }
            if (maximo(vida(self)) * D_003F9E38 <= self->dano && FUN_002cb830(self) > 0.1f &&
                self->estado != 11) {
                FUN_00314f10(self);
            }
            if (FUN_002cc2a0(self) && !self->f490 && self->fase != 3 && !self->f498) {
                FUN_00313d40(self);
            }
        }
        switch (self->estado) {
        case 1:
            FUN_00313a38(self);
            break;
        case 2:
            FUN_00313f98(self);
            break;
        case 3:
            FUN_00315018(self);
            break;
        case 4:
            FUN_00315110(self);
            break;
        case 11:
            FUN_00314038(self);
            break;
        case 12:
            FUN_00314480(self);
            break;
        case 5:
            FUN_00315a20(self);
            break;
        case 6:
            FUN_00316078(self);
            break;
        case 10:
            FUN_00315190(self);
            break;
        case 7:
            FUN_003154b8(self);
            break;
        case 8:
            FUN_00313d88(self);
            break;
        case 9:
            FUN_00313ec0(self);
            break;
        }
    }
    FUN_00312728(self->efeitos);
    {
        Aviso a;

        aviso_init(&a, self, 1.0f);
        FUN_00258758(self, &a);
    }
}
