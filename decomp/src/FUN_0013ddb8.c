/* FUN_0013ddb8: construtor de EffectSpawnGlassDebris: solta seis cacos de vidro no ator, cada um
 * com um empurrao em direcao aleatoria. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    s32 f00;
    s32 handle;          /* 0x04 */
    char *vt;            /* 0x08 */
} Self;

typedef struct Debris {
    char p00[0xF4];
    f32 vx;              /* 0xF4 */
    f32 vy;              /* 0xF8 */
} Debris;

extern char D_003B1F88[];
extern char D_003CB058[], D_003CB068[], D_003CB078[];
extern u32 D_003F7278;

extern void Effect_construct(Self *, void *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Debris *PhProp_construct_0029e230(void *, V3 *, f32, char *, char *, char *, s64, s32, s32);
#else
extern Debris *PhProp_construct_0029e230(void *, V3 *, f32, char *, char *, char *, TargetMask, s32, s32);
#endif
extern void FUN_0029e7b0(Debris *, s32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* ponto sorteado dentro da esfera unitaria */
static inline void rand_sphere(V3 *out)
{
    V3 v;

    v3_set(&v, 0.0f, 0.0f, 0.0f);
    do {
        v.x = 2.0f * frand() - 1.0f;
        v.y = 2.0f * frand() - 1.0f;
        v.z = 2.0f * frand() - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
    *out = v;
}

Self *EffectSpawnGlassDebris_construct(Self *self, Obj *actor)
{
    V3 pos;
    V3 dir;
    s32 i;

    Effect_construct(self, actor);
    self->vt = D_003B1F88;
    pos = *(V3 *)vobj(actor, 1);
    pos.z -= 120.0f;
    for (i = 1; i < 7; i++) {
        Debris *d = PhProp_construct_0029e230(FUN_0017b380(0x248), &pos, 1.0f, D_003CB058, D_003CB068, D_003CB078,
                                 (s64)1 << i, 0x8506, 0);

        if (d) {
            rand_sphere(&dir);
            v3_scale(&dir, 80.0f);
            d->vx = dir.x;
            d->vy = dir.y;
            FUN_0029e7b0(d, 0x600);
        }
    }
    return self;
}
