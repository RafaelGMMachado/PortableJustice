#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor derivado de FUN_0027e0d8 (efeito no ator; hipótese). */
typedef struct {
    s32 a, b, c;
} M14;

typedef struct {
    f32 x, y, z;
    s32 w;
} M20;

struct Obj__FUN_0028dda0 {
    s32 f0;
    s32 f4;
    u32 flags;      /* 0x08 */
    s32 fC;
    char *vt;       /* 0x10 */
    M14 m14;        /* 0x14 */
    M20 m20;        /* 0x20 */
};

struct VT0__FUN_0028dda0 {
    s16 off;
    s16 pad;
    void *ti;
};

struct Target__FUN_0028dda0 {
    char p0[0xC8];
    s32 fC8;
};

extern char D_003BEFA8[];
extern char ActorProjectile_type[];
extern char GameObject_type[];
extern void ProjectileEffect_construct(struct Obj__FUN_0028dda0 *self, void *actor, s32 a2);
extern void *FUN_001367a0(void *actor, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern struct Target__FUN_0028dda0 *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);

static inline struct Target__FUN_0028dda0 *dcast(void *p)
{
    struct VT0__FUN_0028dda0 *vt;

    struct Target__FUN_0028dda0 *r;

    if (p) {
        vt = *(struct VT0__FUN_0028dda0 **)p;
        r = lib_dynamic_cast(vt->ti, ActorProjectile_type, 1, (char *)p + vt->off, GameObject_type, p);
    } else {
        r = 0;
    }
    return r;
}

struct Obj__FUN_0028dda0 *RainingArrowEffect_construct(struct Obj__FUN_0028dda0 *self, void *actor, s32 a2)
{
    M14 *m;
    char *vt;

    ProjectileEffect_construct(self, actor, a2);
    self->m14.a = 0;
    vt = D_003BEFA8;
    /* sem codigo: as duas barreiras so ordenam o escalonador */
    __asm__("" : "=r"(vt) : "0"(vt));
    __asm__("" : "=r"(self) : "0"(self));
    self->vt = vt;
    m = &self->m14;
    m->b = 0;
    m->c = 0;
    self->m20.x = 0;
    self->m20.y = 0;
    self->m20.z = 0;
    self->m20.w = -1;
    FUN_001367a0(actor, -1, 3, 0x1F4, 0x46, 0xFF, 0x28, 0x3C, 0.15f, 2.0f, 0.1f);
    self->flags |= 0x19;
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    dcast(actor)->fC8 = 1;
    return self;
}
