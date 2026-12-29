/* SpellWhirlwind: procura os alvos numa caixa em volta do dono e prende cada um. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

/* Personagem; o alvo do dynamic_cast. */
typedef struct Enemy {
    VEnt *vt;
    s32 x4;
    f32 health;             /* 0x08 */
    char padC[0xCC - 0xC];
    s32 xCC;                /* 0xCC */
} Enemy;
typedef struct VT0 { s16 off; s16 pad; void *ti; } VT0;
typedef struct Mask { s64 v; } Mask;

asm(".extern D_003F7D88_gp, 8");
extern Mask D_003F7D88;
extern void FUN_00182890(V3 *, V3 *, Enemy **, s32);
extern void handle_set(Handle *, void *);
extern s32 FUN_0022bf70(Whirl *, Enemy *);
extern Enemy *lib_dynamic_cast(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern void Swingable_type(void);
extern void GameObject_type(void);
extern void FUN_002c1528(Enemy *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *r, V3 *a, f32 k) { vset(r, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *r, V3 *a, V3 *b) { vset(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *r, V3 *a, V3 *b) { vset(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void vscale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void vinc(V3 *v, V3 *b) { v->x += b->x; v->y += b->y; v->z += b->z; }
static inline void vdec(V3 *v, V3 *b) { v->x -= b->x; v->y -= b->y; v->z -= b->z; }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* dynamic_cast<Enemy *>(o), com o teste de nulo fora. */
#define dcast(o) \
    FUN_00346850(((VT0 *)(o)->vt)->ti, FUN_0039a798, 1, (char *)(o) + ((VT0 *)(o)->vt)->off, FUN_003887f0, (o))

void FUN_0022c2c8(Whirl *self)
{
    V3 lo, hi, t, one, two;
    Enemy *list[32];
    s64 old;
    s32 i;

    vset(&lo, 0.0f, 0.0f, 0.0f);
    vset(&hi, 0.0f, 0.0f, 0.0f);
    hi = *v_pos(self->owner);
    lo = hi;
    vset(&one, 1.0f, 1.0f, 1.0f);
    vmul(&t, &one, self->radius);
    vdec(&lo, &t);
    vset(&two, 1.0f, 1.0f, 2.0f);
    vmul(&t, &two, self->radius);
    vinc(&hi, &t);
    old = D_003F7D88.v;
    D_003F7D88.v = (((((s64)0x8002) << 17) | 0x8218) << 5);
    FUN_00182890(&lo, &hi, list, 32);
    D_003F7D88.v = old;
    for (i = 0; list[i] != 0; i++) {
        Enemy *o = list[i];

        handle_set(&self->target[i], o);
        if (FUN_0022bf70(self, o)) {
            if (o != 0 && dcast(o) && o->health < self->maxHealth) {
                FUN_002c1528(dcast(o));
                dcast(o)->xCC = 0;
            }
            self->flags[i] = actor_get_flags(o);
            FUN_00188fd0(o, self->flags[i] | 0x1A00);
            v_set(v_obj(v_obj(o, 36), 7), 6, o, 8);
        }
    }
    self->active = 1;
}
