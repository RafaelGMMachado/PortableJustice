/* FUN_00217b00 (TiaraProjectile): construtor: posicao, direcao, heroi que lancou, alvo travado, modelo, rastro e som.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C2C, 4");
asm(".extern D_003F8C34, 4");
asm(".extern D_003F8C3C, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x25C];
    void **names;           /* 0x260 */
} Actor;

typedef struct Node { char p00[0xC]; Actor *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Tiara {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[0x68];
    s32 maxLocks;           /* 0x78 */
    Handle hero;            /* 0x7C */
    V3 vel;                 /* 0x80 */
    f32 damage;             /* 0x8C */
    void *model;            /* 0x90 */
    void *tex;              /* 0x94 */
    Handle lock;            /* 0x98 */
    s32 trail;              /* 0x9C */
    s32 locks;              /* 0xA0 */
    s32 homing;             /* 0xA4 */
    s32 hit;                /* 0xA8 */
    s32 age;                /* 0xAC */
    s32 lostAt;             /* 0xB0 */
    s32 fB4;                /* 0xB4 */
    s32 sound;              /* 0xB8 */
    s16 angle;              /* 0xBC */
    s32 explodeAt;          /* 0xC0 */
    V3 fC4;                 /* 0xC4 */
    Handle last;            /* 0xD0 */
    s32 stuck;              /* 0xD4 */
} Tiara;

extern VE D_003B9AA8[];
extern V3 D_004D5838;
extern char D_003DC930[];
extern char D_003DC940[];
extern char *D_003F8C2C;
extern struct { f32 v; } D_003F8C34;
extern Tiara *D_003F8C3C;
extern void Projectile_construct(void *, BYREF(V3), s32);
extern void handle_set(Handle *, void *);
extern Actor *handle_target(Handle *);
extern void GameObject_v2(void *, V3 *);
extern void GameObject_v4(void *, s16);
extern void GameObject_v6(void *, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_00219840(Tiara *, V3 *);
extern void FUN_00181ce8(void *);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);

static inline s32 o_yaw(void *p) { VE *e = &((Actor *)p)->vt[3]; return ((s32 (*)(void *))e->f)((char *)p + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void h_init(Handle *h, void *o) { h->p = 0; handle_set(h, o); }

static inline void h_copy(Handle *h, Handle *src) { h->p = 0; handle_set(h, handle_target(src)); }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_unit(V3 *out, V3 *v)
{
    v3_scale(v, rsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}

Tiara *TiaraProjectile_construct(Tiara *self, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), s32 yaw, s32 maxLocks, Actor *hero, Handle *target, f32 damage)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 d;
    V3 t;
    V3 u;
    V3 *pd;
    Actor *h;

    Projectile_construct(self, BYREF_ARG(pos), 0);
    self->vt = D_003B9AA8;
    self->maxLocks = maxLocks;
    h_init(&self->hero, hero);
    v3_zero(&self->vel);
    self->damage = damage;
    self->model = 0;
    self->tex = 0;
    h_copy(&self->lock, target);
    self->trail = 0;
    self->locks = 0;
    self->homing = 0;
    self->hit = 0;
    self->age = 0;
    self->lostAt = 0;
    self->fB4 = 0;
    self->sound = -1;
    self->angle = o_yaw(hero);
    self->explodeAt = 0;
    self->fC4 = D_004D5838;
    h_init(&self->last, 0);
    self->stuck = 0;
    D_003F8C3C = self;
    GameObject_v2(self, &pos);
    GameObject_v4(self, yaw);
    self->height = 6.0f;
    GameObject_v6(self, 6.0f);
    h = handle_target(&self->hero);
    self->model = lump_get_entry(h->names[0], D_003DC930, 1);
    self->tex = lump_get_entry(h->names[0], D_003DC940, 1);
    t = dir;
    v3_mul(&d, &t, D_003F8C34.v);
    self->vel = d;
    d = self->vel;
    v3_unit(&u, &d);
    pd = &d;
    self->trail = FUN_0018de00(3, 1000, 0.2f, 2, 200, 116, 53, 32);
    FUN_00219840(self, pd);
    FUN_00181ce8(self);
    self->sound = FUN_001a43f8(lump_get_entry(h->names[0], D_003F8C2C, 1), h, 1.0f);
    FUN_001a36b8(self->sound);
    return self;
}
