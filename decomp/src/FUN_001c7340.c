#include "../include/function_names.h"
#include "../include/common.h"

/* Aplica os freios de movimento do ator: zera eixos da velocidade conforme os bits de modo. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    VEnt *vt;                /* 0x000 */
    char pad004[0x364];
    s32 id;                  /* 0x368 */
    char pad36C[0x418];
    s32 state;               /* 0x784 */
} Self;

typedef struct Def {
    char pad00[0x70];
    Obj *brain;              /* 0x70 */
    char pad74[0x44];
} Def;

extern Def D_006C2D60[];
extern s32 FUN_001ccca8(s32);
extern s64 actor_get_flags(Self *);

static inline void get_vel(Obj *o, V3 *out)
{
    VEnt *e = &o->vt[5];

    ((void (*)(V3 *, void *))e->fn)(out, (char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void stop_plane(Obj *o, Self *self, V3 *cur, V3 *v)
{
    VEnt *e = &o->vt[6];
    char *p = (char *)o + e->delta;

    get_vel(o, cur);
    v3_set(v, 0.0f, 0.0f, cur->z);
    ((void (*)(void *, Self *, V3 *))e->fn)(p, self, v);
}

void Player_v26(Self *self, s32 mode, Self *other)
{
    Obj *anim;
    V3 v;
    V3 a;
    V3 b;
    V3 half;
    V3 cur;
    V3 c;
    V3 d;
    V3 e_;
    V3 zero;

    if (FUN_001ccca8(self->id) != 0) {
        Obj *brain = D_006C2D60[self->id].brain;
        VEnt *e = &brain->vt[4];

        ((void (*)(void *, s32, Self *))e->fn)((char *)brain + e->delta, mode, other);
    }
    {
        VEnt *e = &self->vt[35];

        anim = ((Obj *(*)(void *))e->fn)((char *)self + e->delta);
    }
    if (mode & 1) {
        stop_plane(anim, self, &a, &v);
    }
    if (mode & 2) {
        if (other == 0 || (actor_get_flags(self) & 0x800) || (actor_get_flags(other) & 0x1000)) {
            stop_plane(anim, self, &b, &v);
        }
    }
    if (mode & 4) {
        if (self->state == 3) {
            get_vel(anim, &v);
        }
        if (self->state == 4) {
            s32 moving = 0;

            get_vel(anim, &v);
            if (v.x != 0.0f) {
                moving = 1;
            } else {
                get_vel(anim, &a);
                if (a.y != 0.0f)
                    moving = 1;
            }
            if (moving) {
                VEnt *e = &anim->vt[6];
                char *p = (char *)anim + e->delta;

                get_vel(anim, &cur);
                v3_set(&half, cur.x * 0.96f, cur.y * 0.96f, cur.z * 0.96f);
                ((void (*)(void *, Self *, V3 *))e->fn)(p, self, &half);
                get_vel(anim, &half);
                get_vel(anim, &c);
                {
                    f32 sq = half.x * c.x;

                    get_vel(anim, &d);
                    get_vel(anim, &e_);
                    sq += d.y * e_.y;
                    if (sq < 20.0f) {
                        VEnt *se = &anim->vt[6];
                        char *sp = (char *)anim + se->delta;

                        v3_set(&zero, 0.0f, 0.0f, 0.0f);
                        ((void (*)(void *, Self *, V3 *))se->fn)(sp, self, &zero);
                    }
                }
            }
        }
        {
            VEnt *e = &anim->vt[6];
            char *p = (char *)anim + e->delta;

            get_vel(anim, &a);
            get_vel(anim, &b);
            v3_set(&v, a.x, b.y, 0.0f);
            ((void (*)(void *, Self *, V3 *))e->fn)(p, self, &v);
        }
    }
}
