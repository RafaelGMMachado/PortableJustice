#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Combo {
    u8 _0[0x10];
    s32 estado;     /* 0x10 */
} Combo;

typedef struct Ator {
    VE *vt;
    u8 _4[0xA4];
    u8 anim[0x1B8]; /* 0xA8 */
    u8 *golpes;     /* 0x260 */
    u8 _264[0x104];
    s32 heroi;      /* 0x368 */
    u8 _36C[0x240];
    Combo combo;    /* 0x5AC */
} Ator;

typedef struct Golpe {
    Ator *ator;     /* 0x00 */
    s32 inicio;     /* 0x04 */
    s32 fim;        /* 0x08 */
    s32 _C;
    f32 fator;      /* 0x10 */
} Golpe;

typedef struct Heroi {
    s32 classe;
    u8 _4[0xB4];
} Heroi;

typedef struct VT0 {
    s16 off;
    s16 pad;
    void *ti;
} VT0;

extern Heroi D_006C2D60[];
extern s32 D_003F736C;
extern s64 D_003F7D88;
extern s32 FUN_001ca4f0(Ator *);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern void BreakableCar_type(void);
extern void GameObject_type(void);
extern Obj *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);
extern s32 FUN_001864b8(Ator *, Obj *, f32 *, s32);
extern void FUN_00270248(Obj *, Ator *, f32);
extern void FUN_001c8b68(Ator *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_sub(V3 *a, const V3 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void v3_add(V3 *a, const V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline Obj *componente(Ator *a)
{
    VE *e = &a->vt[35];
    return ((Obj *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline V3 *v3_zera(V3 *v)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    return v;
}

static inline void para(Obj *o, Ator *a)
{
    VE *e = &o->vt[6];
    V3 zero;

    ((void (*)(void *, Ator *, V3 *))e->fn)((char *)o + e->delta, a, v3_zera(&zero));
}

static inline void expande(V3 *lo, V3 *hi, f32 r)
{
    V3 t;
    V3 a;
    V3 b;

    v3_set(&a, 0.1f, 0.1f, 10.0f);
    v3_scale(&t, &a, r);
    v3_sub(lo, &t);
    v3_set(&b, 0.1f, 0.1f, 10.0f);
    v3_scale(&t, &b, r);
    v3_add(hi, &t);
}

static inline Obj *dados(Ator *a)
{
    VE *e = &a->vt[39];
    return ((Obj *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline f32 altura(Obj *o)
{
    VE *e = &o->vt[16];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline const V3 *posicao(Ator *a)
{
    VE *e = &a->vt[1];
    return ((const V3 *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline f32 alcance(Ator *a)
{
    VE *e = &a->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)a + e->delta);
}

static inline Obj *dcast(Obj *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = (VT0 *)p->vt;
    return lib_dynamic_cast(vt->ti, BreakableCar_type, 1, (char *)p + vt->off, GameObject_type, p);
}

/* Golpe em area: toca a animacao e fere ate cinco alvos numa caixa em volta do ator. */
void PlayerStateLanding_v1(Golpe *self)
{
    void *anim;

    if (FUN_001ca4f0(self->ator) == 1) {
        anim = *(void **)(self->ator->golpes + 0xFC);
        FUN_00106a88(0.1f, self->ator->anim, anim, 6);
    } else if (FUN_001ca4f0(self->ator) == 4) {
        anim = *(void **)(self->ator->golpes + 0x1AC);
        FUN_00106a88(0.1f, self->ator->anim, anim, 6);
    } else {
        anim = *(void **)(self->ator->golpes + 0xC4);
        FUN_00106a88(0.1f, self->ator->anim, anim, 6);
    }
    self->inicio = D_003F736C;
    para(componente(self->ator), self->ator);
    {
        Combo *combo;

        if (D_006C2D60[self->ator->heroi].classe == 4 && (combo = &self->ator->combo)->estado == 2) {
            combo->estado = 0;
            self->fator = 2.0f;
            self->fim = self->inicio + (FUN_001085f8(anim) >> 1);
        } else {
            self->fator = 1.0f;
            self->fim = self->inicio + FUN_001085f8(anim);
        }
    }
    if (altura(dados(self->ator)) < posicao(self->ator)->z) {
        f32 r = alcance(self->ator);
        V3 lo;
        V3 hi;
        s32 i;

        v3_set(&lo, 0.0f, 0.0f, 0.0f);
        v3_set(&hi, 0.0f, 0.0f, 0.0f);
        hi = *posicao(self->ator);
        lo = hi;
        expande(&lo, &hi, r);
        {
        Obj *alvos[12]; /* so as 5 primeiras sao usadas; 12 reproduz o quadro de pilha */

        lib_memset(alvos, 0, 5 * sizeof(Obj *));
        {
            s64 old = D_003F7D88;

            D_003F7D88 = 0x800200;
            FUN_00182890(&lo, &hi, alvos, 5);
            D_003F7D88 = old;
        }
        for (i = 0; alvos[i]; i++) {
            Obj *alvo = dcast(alvos[i]);
            f32 ponto[4];

            if (alvo && (FUN_001864b8(self->ator, alvo, ponto, 0) & 2)) {
                f32 dano;

                switch (D_006C2D60[self->ator->heroi].classe) {
                case 3:
                case 6:
                    dano = -15.0f;
                    break;
                case 2:
                case 4:
                    dano = -25.0f;
                    break;
                default:
                    dano = -35.0f;
                    break;
                }
                FUN_00270248(alvo, self->ator, dano);
            }
        }
        }
    }
    FUN_001c8b68(self->ator);
}
