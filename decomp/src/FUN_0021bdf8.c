/* FUN_0021bdf8 (SpellMindControl): atualiza o brilho da mao e, no quadro do evento, lanca o projetil. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Mat34 { V3 x, y, z, p; } Mat34;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[4];
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0xC];
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Fx { s32 on; s32 id; } Fx;
typedef struct SpellMindControl {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 tEnd;               /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Fx fx;                  /* 0x3C */
    Mat34 mtx;              /* 0x44 */
} SpellMindControl;
typedef SpellMindControl Self;

/* parte do objeto com a vtable em +0x10 */
typedef struct Part { char p00[0x10]; VE *vt; } Part;
typedef struct Obj { VE *vt; char p04[0x54]; Part *part; /* 0x58 */ } Obj;
typedef struct Mind {
    char p00[4];
    f32 *speed;             /* 0x04 */
    char p08[0xC];
    s32 time;               /* 0x14 */
    s32 level;              /* 0x18 */
} Mind;

extern V3 D_004D5838;
extern char D_006C5850[], D_003DCD80[], D_003D8ED0[];
extern s32 D_003F736C;
extern void FUN_001894d0(V3 *, Actor *, s32);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat34 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void *FUN_0017b380(s32);
extern Obj *ActorProjectile_construct_0027bd50(void *, Actor *, V3 *, V3 *, s32, char *);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void MindControlEffect_type(void);
extern void ProjectileEffect_type(void);

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void yaw_dir(V3 *r, Actor *o)
{
    f32 x = FUN_00142c98(o->yaw);

    v3_set(r, x, FUN_00142d50(o->yaw), 0.0f);
}
static inline void mtx_make(Mat34 *m, V3 *p, V3 *q, V3 *tp, V3 *tq, f32 k) { *tp = *p; *tq = *q; FUN_00143180(m, tp, tq, k); }
static inline void fx_begin(Fx *f)
{
    if (!FUN_0018af88(f->id)) {
        f->id = FUN_0018ac88();
        f->on = 1;
    }
    FUN_0018ad50(f->id);
}
static inline void *ov(Obj *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline Mind *as_mind(Part *p)
{
    VE *v;

    if (!p)
        return 0;
    v = p->vt;
    return lib_dynamic_cast(v->f, (void *)MindControlEffect_type, 1, (char *)p + v->d, (void *)ProjectileEffect_type, p);
}
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)

void SpellMindControl_v4(Self *self, BYREF_PARAM(V3, at_))
{ BYREF_LOCAL(V3, at_)
    V3 at, a, b, c, d;
    Fx *fx;

    if (self->ev) {
        FUN_001894d0(&at, self->o, 9);
        v3_set(&a, 0.0f, 1.0f, 0.0f);
        mtx_make(&self->mtx, &at, &a, &b, &c, 1.0f);
        fx = &self->fx;
        fx_begin(fx);
        FUN_0018adc8(fx->id, &self->mtx);
        yaw_dir(&b, self->o);
        v3_mul(&a, &b, 8.0f);
        particle_add(D_006C5850, &a, &D_004D5838, b.z);
        FUN_0018ad88(fx->id);
        if (self->ev && !FUN_00108860(self->o->pool, self->anim, self->ev, 1)) {
            Obj *obj;
            Mind *m;
            void *mem;

            FUN_001894d0(&a, self->o, 9);
            yaw_dir(&d, self->o);
            v3_mul(&b, &d, 12.0f);
            v3_add(&at, &a, &b);
            mem = FUN_0017b380(0xD0);
            {
                Actor *o = self->o;

                yaw_dir(&a, o);
                obj = ActorProjectile_construct_0027bd50(mem, o, &at, &a, 0x35, D_003DCD80);
            }
            m = as_mind(obj->part);
            m->time = stat(self, D_003D8ED0) * 60.0f;
            *m->speed = 200.0f;
            m->level = level(self);
            {
                Obj *w = ov(obj, 0x118);
                VE *e = VENT(w, 0x30);
                char *t = (char *)w + e->d;
                V3 *r = &b;
                Obj *src = ov(obj, 0x118);
                VE *e2 = VENT(src, 0x28);

                ((void (*)(V3 *, void *))e2->f)(r, (char *)src + e2->d);
                v3_mul(&a, &b, *m->speed);
                ((void (*)(void *, Obj *, V3 *))e->f)(t, obj, &a);
            }
            self->ev = 0;
        }
    }
    if (D_003F736C >= self->tEnd)
        spell_end(self);
}
