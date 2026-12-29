/* FUN_002e02c0: atualizacao por quadro de um projetil/efeito; apos um tempo (ou quando
 * pedido) solta uma explosao na propria posicao. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    char p4[0x17C];
    s32 timer;              /* 0x180 */
    s32 state;              /* 0x184 */
    s32 request;            /* 0x188 */
    s32 requested;          /* 0x18C */
    s32 x190;
    s32 done;               /* 0x194 */
} Obj;

typedef V3 *(*PosFn)(void *);

extern void FUN_002e0c58(Obj *self);
extern void FUN_002e0990(Obj *self);
extern void FUN_002e0800(Obj *self);
extern void FUN_002e0518(Obj *self);
extern void FUN_00182110(Obj *self);
extern void *FUN_0017b380(s32 size);
extern void boss_PortalBall_construct(void *mem, BYREF(V3) pos);
extern void *lump_get_entry(void *a, void *b, s32 c);
extern void FUN_001a4640(void *s, BYREF(V3) pos, f32 scale);
extern s32 FUN_002cb710(f32 t);
extern void FUN_002cbd38(Obj *self, f32 a, f32 b);
extern void SimpleAnimatedObject_v23(Obj *self);
extern char D_003E7DC8[];
extern char D_003E7E58[];
extern f32 D_003FBC64;
extern s32 D_003FBC74; /* fora do alcance do $gp */
asm(".extern D_003FBC74, 16");

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V3 get_pos(Obj *o) {
    VE *e = VENT(o, 1);
    return *((PosFn)e->f)(THIS(o, e));
}

static inline void explode(Obj *self) {
    FUN_00182110(self);
    boss_PortalBall_construct(FUN_0017b380(0x198), BYREF_ARG(get_pos(self)));
}

static inline void boom_sound(Obj *self) {
    void *s = lump_get_entry(D_003E7DC8, D_003E7E58, 1);
    FUN_001a4640(s, BYREF_ARG(get_pos(self)), 1.0f);
}

void boss_Portal_v23(Obj *self) {
    FUN_002e0c58(self);
    FUN_002e0990(self);
    if (self->state == 0) {
        FUN_002e0800(self);
    }
    if (self->timer >= D_003FBC74) {
        FUN_002e0518(self);
    }
    self->timer++;
    if (self->state == 0 && self->timer >= 600 && self->done == 0) {
        explode(self);
        self->done = 1;
        boom_sound(self);
    }
    if (self->request != 0 && self->requested == 0 && self->done == 0) {
        explode(self);
        self->done = 1;
        self->requested = 1;
        boom_sound(self);
    }
    if (FUN_002cb710(1.0f) != 0) {
        FUN_002cbd38(self, D_003FBC64, 1.0f);
    }
    SimpleAnimatedObject_v23(self);
}
