#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    VE *vt;
    u8 _4[0x3C];
    u64 estado;     /* 0x40 */
} Obj;
typedef struct Handle { Obj *p; } Handle;

typedef struct Chefe {
    u8 _0[0x174];
    s32 f174;       /* 0x174 */
    u8 _178[8];
    Handle alvo;    /* 0x180 */
    Handle item1;   /* 0x184 */
    Handle item2;   /* 0x188 */
    s32 tempo;      /* 0x18C */
    s32 passo;      /* 0x190 */
    s32 ativo;      /* 0x194 */
    s32 cancela;    /* 0x198 */
    s32 f19C;       /* 0x19C */
    s32 cria;       /* 0x1A0 */
    s32 solido;     /* 0x1A4 */
    u8 _1A8[0x1C];
    V3 ponto;       /* 0x1C4 */
} Chefe;

extern char D_003E56A0[];
extern char D_003E56B0[];
extern char D_003E56C0[];
extern char D_003E56D0[];
extern char D_003E56E0[];
extern char D_003E56F0[];
extern char D_003E5708[];
extern char D_003E5720[];
extern char D_003E5730[];
extern char D_003E5740[];

extern void SimpleAnimatedObject_v23(Chefe *);
extern void FUN_002a5670(Chefe *);
extern void FUN_002a40e0(Chefe *, char *, s32);
extern s32 FUN_002a4648(Chefe *);
extern void FUN_002a4b60(Chefe *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_001a5a88(char *, char *, Chefe *, f32);
extern Obj *FUN_001846f0(char *, V3 *, s32, s32);
extern void handle_set(Handle *, Obj *);
extern void FUN_001230f0(Obj *, f32, f32, s32, s32);
extern void FUN_00296300(void);
extern void *FUN_0017b380(s32);
extern void dirty_ParticleEffect_construct(void *, V3 *, s32);

static inline Obj *corpo(Obj *o)
{
    VE *e = &o->vt[36];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline Obj *fisica(Obj *o)
{
    VE *e = &o->vt[13];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_massa(Obj *o, f32 v)
{
    VE *e = &o->vt[10];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void set_atrito(Obj *o, f32 v)
{
    VE *e = &o->vt[16];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void set_mascara(Obj *o, s32 v)
{
    VE *e = &o->vt[8];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline s32 vazio(Handle *h)
{
    return h->p == 0;
}

/* Maquina de estados do ataque: no passo 3 cria um objeto no ponto marcado. */
void TeleportingColumn_v23(Chefe *self)
{
    SimpleAnimatedObject_v23(self);
    FUN_002a5670(self);
    if (!self->ativo) {
        return;
    }
    if (self->passo == 0) {
        FUN_002a40e0(self, D_003E56C0, 6);
        self->passo = 1;
    } else if (self->passo == 1) {
        if (FUN_002a4648(self)) {
            FUN_002a40e0(self, D_003E56D0, 6);
            self->passo = 2;
            if (self->solido) {
                self->f174 = 1;
                FUN_00188fd0(self, actor_get_flags(self) & ~((u64)1 << 39));
            }
        }
    } else if (self->passo == 2) {
        if (FUN_002a4648(self)) {
            FUN_002a40e0(self, D_003E56A0, 3);
            self->f19C = 1;
            self->passo = 3;
            FUN_001a5a88(D_003E56E0, D_003E56F0, self, 1.0f);
        }
    } else if (self->passo == 3) {
        self->tempo++;
        if (self->tempo == 1 && self->cria) {
            V3 pos = self->ponto;
            Obj *o = FUN_001846f0(D_003E56B0, &pos, 0, 0);

            if (o) {
                f32 zero = 0.0f;

                FUN_00188fd0(o, actor_get_flags(o) | ((u64)1 << 43));
                set_massa(fisica(corpo(o)), 10000.0f);
                set_atrito(fisica(corpo(o)), 200.0f);
                set_massa(fisica(corpo(o)), 100000.0f);
                set_mascara(fisica(corpo(o)), 0xFFFE);
                handle_set(&self->alvo, o);
                set_atrito(o, zero);
                FUN_001230f0(o, zero, 1.0f, 0xF, 0);
                o->estado = (o->estado & 0xFF03FFFFFFFFFFFFULL) | ((u64)1 << 54);
                if (vazio(&self->item1)) {
                    handle_set(&self->item1, o);
                } else if (vazio(&self->item2)) {
                    handle_set(&self->item2, o);
                }
                {
                    V3 *p = &self->ponto;

                    FUN_00296300();
                    dirty_ParticleEffect_construct(FUN_0017b380(0x68), p, 6);
                }
            }
        }
        FUN_001a5a88(D_003E56E0, D_003E5708, self, 1.0f);
        FUN_002a4b60(self);
    }
    if (self->cancela && self->passo == 3) {
        FUN_00188fd0(self, actor_get_flags(self) | ((u64)1 << 39));
        self->f19C = 0;
        FUN_002a40e0(self, D_003E5720, 6);
        self->f174 = 0;
        self->passo = 4;
        FUN_00188fd0(self, actor_get_flags(self) | ((u64)1 << 39));
    } else if (self->passo == 4) {
        if (FUN_002a4648(self)) {
            FUN_002a40e0(self, D_003E5730, 6);
            self->passo = 5;
        }
    } else if (self->passo == 5) {
        if (FUN_002a4648(self)) {
            FUN_002a40e0(self, D_003E5740, 3);
            self->tempo = 0;
            self->passo = 0;
            self->cancela = 0;
            self->ativo = 0;
            handle_set(&self->alvo, 0);
        }
    }
}
