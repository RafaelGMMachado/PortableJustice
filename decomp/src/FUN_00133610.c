/* FUN_00133610: construtor de um efeito com quatro emissores presos a seis pontos do objeto (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
};

typedef struct Obj {
    struct VEnt *vt;
} Obj;

typedef V3 *(*PtrFn)(void *self);

typedef struct Mask {
    u8 layers;
    u8 active;
} Mask;

static inline void mask_init(Mask *m)
{
    m->layers = 0x1F;
    m->active &= 0xFE;
}

typedef struct Self {
    s32 p0;
    char handle[4];             /* 0x004 */
    void *vt;                   /* 0x008 */
    Mask mask;                  /* 0x00C */
    void *trail[4];             /* 0x010 */
    V3 a;                       /* 0x020 */
    V3 b;                       /* 0x02C */
    V3 c;                       /* 0x038 */
    V3 d;                       /* 0x044 */
    V3 e;                       /* 0x050 */
    V3 f;                       /* 0x05C */
    V3 origin;                  /* 0x068 */
} Self;

extern char D_003B35E8[];

extern void Effect_construct(Self *self, Obj *owner);
extern void *FUN_0018de00(s32 a, s32 b, f32 t, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void *handle_target(void *handle);
extern void FUN_001894d0(V3 *out, void *obj, s32 which);
extern void FUN_0018e058(void *trail, V3 *a, V3 *b, f32 t);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Self *EffectFlashIdle_construct(Self *self, Obj *owner)
{
    V3 t;
    V3 u;
    V3 v;
    s32 i;
    struct VEnt *ent;

    Effect_construct(self, owner);
    self->vt = D_003B35E8;
    mask_init(&self->mask);
    v3_set(&self->a, 0.0f, 0.0f, 0.0f);
    v3_set(&self->b, 0.0f, 0.0f, 0.0f);
    v3_set(&self->c, 0.0f, 0.0f, 0.0f);
    v3_set(&self->d, 0.0f, 0.0f, 0.0f);
    v3_set(&self->e, 0.0f, 0.0f, 0.0f);
    v3_set(&self->f, 0.0f, 0.0f, 0.0f);
    v3_set(&self->origin, 0.0f, 0.0f, 0.0f);
    self->trail[0] = FUN_0018de00(3, 0x9C4, 0.25f, 2, 0x40, 0xF, 0xF, 0xFF);
    self->trail[1] = FUN_0018de00(3, 0x9C4, 0.25f, 2, 0x40, 0xF, 0xF, 0xFF);
    self->trail[2] = FUN_0018de00(3, 0x5DC, 0.25f, 2, 0x66, 0x66, 0, 0xFF);
    self->trail[3] = FUN_0018de00(3, 0x5DC, 0.25f, 2, 0x66, 0x66, 0, 0xFF);
    FUN_001894d0(&t, handle_target(self->handle), 4);
    self->a = t;
    FUN_001894d0(&t, handle_target(self->handle), 6);
    self->b = t;
    FUN_001894d0(&t, handle_target(self->handle), 5);
    self->c = t;
    FUN_001894d0(&t, handle_target(self->handle), 7);
    self->d = t;
    FUN_001894d0(&t, handle_target(self->handle), 2);
    self->e = t;
    FUN_001894d0(&t, handle_target(self->handle), 3);
    self->f = t;
    for (i = 0; i < 10; i++) {
        t = self->a;
        u = self->b;
        FUN_0018e058(self->trail[0], &t, &u, 1.0f);
        t = self->b;
        v = self->e;
        FUN_0018e058(self->trail[2], &t, &v, 1.0f);
        t = self->c;
        u = self->d;
        FUN_0018e058(self->trail[1], &t, &u, 1.0f);
        t = self->d;
        u = self->f;
        FUN_0018e058(self->trail[3], &t, &u, 1.0f);
    }
    ent = &owner->vt[1];
    self->origin = *((PtrFn)ent->fn)((char *)owner + ent->delta);
    return self;
}
