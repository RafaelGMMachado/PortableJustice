/* FUN_00306650: um quadro do ataque de um chefe: avança a sequência de animações, acerta quem está no alcance e no
 * ângulo, e move o personagem. Devolve se o ataque já pode acabar. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
struct Step { f32 speed; f32 near; f32 far; f32 arc; f32 yaw; f32 damage; u32 kind; };
struct Attack { s32 f0[4]; s32 above; s32 below; s32 time; s32 f1C; struct Step step[5]; };
struct Ent { char *vt; char p4[0x218]; s32 level; char p220[0x250]; Handle target; char p474[8]; s32 trail; };
struct Slot { char p0[0x6C]; struct Ent *obj; char p70[0x48]; };
struct Self {
    s32 start;              /* 0x00 */
    s32 f4[2];
    s32 mode;               /* 0x0C */
    void *clip;             /* 0x10 */
    s32 anim;               /* 0x14 */
    struct Attack *atk;     /* 0x18 */
    s32 i;                  /* 0x1C */
    s32 n;                  /* 0x20 */
    s32 frame;              /* 0x24 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)

extern char D_003E9C78[], D_003E9E10[];
extern s32 D_003F736C;
asm(".extern D_003FBDC8, 4");
asm(".extern D_003FBDCC, 4");
extern s32 D_003FBDC8;
extern s32 D_003FBDCC;
extern f32 D_003FBDD4;
extern f32 D_003FBDD8;
extern struct Slot D_006C2D60[];
extern struct Attack D_006CD248[3], D_006CD450[3], D_006CD658[3], D_006CD860[3];
extern V3 D_006CDDD8, D_006CDDE8;

extern f32 sqrtf(f32);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void list_free_all(void *);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_001a5a88(char *, char *, void *, f32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void FUN_00305a18(struct Ent *, V3 *, s32);
extern void FUN_003062b0(struct Ent *, V3 *, V3 *);
extern void FUN_00306ef0(struct Self *, struct Ent *);
extern s32 lib_fixunssfsi(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

s32 GuardianAttackState_MeleeAttack_v4(struct Self *self, struct Ent *obj)
{
    union {
        struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; } v;
        Handle h;
    } u;
    s32 lim = 80;

    self->frame++;
    FUN_00306ef0(self, obj);
    if (self->mode == 0 && self->frame == 60 && obj->level > 0)
        FUN_001a5a88(D_003E9C78, D_003E9E10, obj, 1.0f);
    if (self->mode == 2 && self->frame == 30 && obj->level > 0)
        FUN_001a5a88(D_003E9C78, D_003E9E10, obj, 1.0f);
    if (self->anim) {
        if (!FUN_00108860(vget(vget(vget(obj, 0x120), 0x40), 0x58), self->clip, self->anim, 1)) {
            struct Step *st = &self->atk->step[self->i - 1];
            s32 i;

            self->anim = 0;
            if (self->i != self->n) {
                self->anim = FUN_00108660(self->clip, 3, self->atk->step[self->i].speed);
                self->i++;
            }
            for (i = 0; i < 2; i++) {
                struct Ent *t = D_006C2D60[i].obj;
                f32 dist, dz;
                s16 ang;

                if (actor_get_flags(t) & 0x800000)
                    continue;
                {
                    V3 *a = POS(t);

                    v3sub(&u.v.a, a, POS(obj));
                    dist = sqrtf(u.v.a.x * u.v.a.x + u.v.a.y * u.v.a.y);
                }
                {
                    V3 *a = POS(t);

                    dz = a->z - POS(obj)->z;
                }
                if (dist < st->near)
                    continue;
                if (dist > st->far)
                    continue;
                if (!((self->atk->above && dz >= D_003FBDD4) || (self->atk->below && dz < D_003FBDD8)))
                    continue;
                {
                    f32 dy, dx;
                    V3 *a = POS(t);

                    dy = a->y - POS(obj)->y;
                    a = POS(t);
                    dx = a->x - POS(obj)->x;
                    ang = FUN_00142d70(dy, dx) - YAW(obj);
                }
                ang -= (s32)(st->yaw * 65535.0f / 360.0f);
                if (__builtin_abs(ang) * 0.0054932479f > st->arc)
                    continue;
                FUN_00163408(st->damage, st->damage, t, obj, st->kind, 0, 0, 0, 0);
            }
        }
    }
    if (self->atk == &D_006CD450[obj->level] || self->atk == &D_006CD658[obj->level]) {
        u.h.ref = 0;
        handle_set(&u.h, handle_target(&obj->target));
        {
            V3 *a = POS(handle_target(&u.h));

            v3sub(&u.v.b, a, POS(obj));
        }
        u.v.c = u.v.b;
        if (!(u.v.c.x == 0.0f && u.v.c.y == 0.0f && u.v.c.z == 0.0f)) {
            v3scale(&u.v.c, &u.v.c, rsqrt_approx(u.v.c.x * u.v.c.x + u.v.c.y * u.v.c.y + u.v.c.z * u.v.c.z));
            u.v.d = u.v.c;
            FUN_00305a18(obj, &u.v.c, 0);
        }
        list_free_all(&u.h);
    }
    if (self->atk == D_006CD248) {
        if (self->frame == 54)
            obj->trail = 1;
        if (self->frame == 68)
            obj->trail = 0;
        if (!D_003FBDC8) {
            D_006CDDD8.x = 0.0f;
            D_006CDDD8.y = 0.0f;
            D_006CDDD8.z = 0.0f;
            D_003FBDC8 = 1;
        }
        u.v.a = *POS(obj);
        if (self->frame >= 54 && !(lim < self->frame))
            FUN_003062b0(obj, &D_006CDDD8, &u.v.a);
        D_006CDDD8 = u.v.a;
    }
    if (self->atk == &D_006CD860[obj->level]) {
        if (self->frame == 47)
            obj->trail = 1;
        if (self->frame == 113)
            obj->trail = 0;
        if (!D_003FBDCC) {
            D_006CDDE8.x = 0.0f;
            D_006CDDE8.y = 0.0f;
            D_006CDDE8.z = 0.0f;
            D_003FBDCC = 1;
        }
        u.v.a = *POS(obj);
        if (self->frame >= 47)
            FUN_003062b0(obj, &D_006CDDE8, &u.v.a);
        D_006CDDE8 = u.v.a;
    }
    {
        f32 k = vflt(obj, 0x78);
        V3 *p = &u.v.b;
        char *c = vget(vget(obj, 0x120), 0x40);
        struct VE *e = VENT(c, 0x40);

        c += e->d;
        ((void (*)(V3 *, void *, s32))e->f)(p, c, YAW(obj));
        v3scale(&u.v.a, &u.v.b, k);
        FUN_00186828(obj, &u.v.a, 0, 0, 0, 0);
    }
    return D_003F736C < self->start - self->atk->time;
}
