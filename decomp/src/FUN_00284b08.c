/* Construtor: carrega dois recursos e, se houver ator, os aplica ao componente dele com velocidade e
   quadro aleatorios. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vtbl;
} Object;

typedef struct {
    char pad0[8];
    s32 flags;              /* 0x08 */
    char padC[4];
    void *vtbl;             /* 0x10 */
} Obj;

typedef Object *(*PFComp)(void *self);
typedef void (*PFRes)(void *self, void *res);
typedef void (*PFInt)(void *self, s16 v);

extern void ProjectileEffect_construct(Obj *self, Object *actor, s32 kind);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern char D_003BF468[];
extern char D_003E4568[];
extern char D_003E4578[];
extern char D_003E4588[];
extern struct {
    u32 seed;
} D_003F7278;
typedef void (*PFScale)(void *self, f32 v);

static inline s32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 rndf(void) {
    return (f32)rnd() * (1.0f / 65536.0f);
}

#define VCALL(T, o, i) \
    ((T)(o)->vtbl[i].f)
#define VTHIS(o, i) \
    ((char *)(o) + (o)->vtbl[i].d)

static inline void apply(Object *c, s32 i, void *res) {
    VCALL(PFRes, c, i)(VTHIS(c, i), res);
}

static inline Object *component(Object *actor) {
    return VCALL(PFComp, actor, 39)(VTHIS(actor, 39));
}

Obj *StickyLougieDebris_construct(Obj *self, Object *actor, s32 kind) {
    void *resA;
    void *resB;

    ProjectileEffect_construct(self, actor, kind);
    self->vtbl = D_003BF468;
    resA = lump_get_entry(D_003E4568, D_003E4578, 1);
    resB = lump_get_entry(D_003E4568, D_003E4588, 1);
    if (actor) {
        apply(component(actor), 3, resA);
        apply(component(actor), 5, resB);
        VCALL(PFScale, actor, 16)(VTHIS(actor, 16), rndf() * 0.8f + 0.2f);
        VCALL(PFInt, actor, 4)(VTHIS(actor, 4), (u32)rnd() % 0xFFFE);
    }
    self->flags |= 0x40;
    return self;
}
