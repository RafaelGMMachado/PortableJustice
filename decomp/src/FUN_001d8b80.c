/* Estado de investida do heroi: corre ate o alvo, agarra e encerra o golpe. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F737C, 16");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Weapon { char p0[0xC]; VEnt *vt; } Weapon;
typedef struct Grab { char p0[0x30]; VEnt *vt; } Grab;
typedef struct Info { char p0[0xA4]; void *anim; } Info;
typedef struct Hero {
    VEnt *vt;
    char p4[0xA8 - 4];
    char anim[0x260 - 0xA8];
    Info *info;
    char p264[0x368 - 0x264];
    s32 player;
    char p36C[0x5A8 - 0x36C];
    s32 f5A8;
    char p5AC[0x72C - 0x5AC];
    Weapon *weapons[22];
    s32 cur;
    char p788[4];
    s32 f78C;
    char p790[0x830 - 0x790];
    Grab *grab;
} Hero;
typedef struct Pad { char p0[0x10]; u32 buttons; } Pad;
typedef struct Self {
    Hero *hero;
    s32 start;
    s32 end;
    char pC[4];
    u8 state;
    s32 f14;
    f32 range;
    V2 target;
    V3 vel;
} Self;
typedef struct Player { s32 type; char p4[0xB8 - 4]; } Player;

extern f32 D_003F737C;
extern s32 D_003F736C;
extern s32 D_003FABF4;
extern s8 D_003F7D52;
extern u32 D_003FAD00[2];
extern Player D_006C2D60[];

extern s32 FUN_001c5118(Hero *, V3 *, s32 *);
extern s32 FUN_001c5478(Hero *, s32, Pad *, V3 *);
extern s32 FUN_001085f8(void *);
extern void FUN_00106938(void *, void *, s32, f32, f32);

static inline Obj *body(Hero *h)
{
    VEnt *e = &h->vt[35];

    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline void body_move(Obj *o, Hero *h, V3 *v)
{
    VEnt *e = &o->vt[6];

    ((void (*)(void *, Hero *, V3 *))e->fn)((char *)o + e->delta, h, v);
}

static inline V3 body_vel(Obj *o)
{
    VEnt *e = &o->vt[5];

    return ((V3 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void body_vel_to(V3 *r, Obj *o)
{
    VEnt *e = &o->vt[5];

    ((void (*)(V3 *, void *))e->fn)(r, (char *)o + e->delta);
}

static inline void body_speed(Obj *o, f32 s)
{
    VEnt *e = &o->vt[10];

    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, s);
}

static inline V3 *get_pos(Hero *h)
{
    VEnt *e = &h->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline void grab_release(Grab *g)
{
    VEnt *e = &g->vt[2];

    ((void (*)(void *))e->fn)((char *)g + e->delta);
}

static inline void hero_weapon(Hero *h, s32 v)
{
    Weapon *w = h->weapons[h->cur];
    VEnt *e = &w->vt[5];

    if (((s32 (*)(void *, s32))e->fn)((char *)w + e->delta, v))
        h->f78C = v;
}

static inline s32 is_boss(Hero *h)
{
    s32 t = D_006C2D60[h->player].type;

    return t == 5 || t == 7 || t == 8;
}

static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

void PlayerStateKnockBack_v3(Self *self, Pad *pad)
{
    V3 dir;

    if (self->state == 0) {
        V2 pos, d;
        f32 dist;
        s32 hit;

        hit = 0;
        body_move(body(self->hero), self->hero, &self->vel);
        dir = body_vel(body(self->hero));
        self->vel.x *= 0.994f;
        self->vel.y *= 0.994f;
        self->vel.z = 0.0f;
        v2_set(&pos, get_pos(self->hero)->x, get_pos(self->hero)->y);
        v2_set(&d, pos.x - self->target.x, pos.y - self->target.y);
        dist = d.x * d.x + d.y * d.y;
        if (D_003FABF4 >= 2 && D_003F7D52 == 0) {
            s32 mask = 0;

            hit = FUN_001c5118(self->hero, &dir, &mask);
        }
        FUN_001c5478(self->hero, 5, pad, &dir);
        if (hit || self->range < dist) {
            goto stop;
        } else {
            V3 v;
            V3 *p = &v;

            body_vel_to(p, body(self->hero));
            if (v.x * v.x + v.y * v.y < 400.0f) {
            stop:
                body_speed(body(self->hero), -D_003F737C / 60.0f);
                self->f14 = 0x13;
                self->state = 2;
            }
        }
        if (self->state != 2) {
            Hero *h = self->hero;

            if (pad->buttons & D_003FAD00[h->player]) {
                void *anim = h->info->anim;

                if (anim) {
                    void *a = h->anim;

                    body_speed(body(h), -D_003F737C / 60.0f);
                    self->start = D_003F736C;
                    self->end = D_003F736C + FUN_001085f8(anim);
                    FUN_00106938(a, anim, 0x806, 0.1f, 0.1f);
                    self->state = 1;
                }
            }
        }
    } else if (self->state == 2) {
        dir = body_vel(body(self->hero));
        FUN_001c5478(self->hero, 5, pad, &dir);
    } else if (self->state == 1) {
        FUN_001c5478(self->hero, 5, pad, 0);
        if (is_boss(self->hero))
            grab_release(self->hero->grab);
        if (D_003F736C >= self->end) {
            self->state = 5;
            hero_weapon(self->hero, 0);
        }
    } else if (self->state == 3) {
        FUN_001c5478(self->hero, 5, pad, 0);
        if (D_003F736C >= self->end) {
            self->state = 5;
            self->hero->f5A8 = 0xE;
            hero_weapon(self->hero, 5);
        }
    } else if (self->state == 4) {
        FUN_001c5478(self->hero, 5, pad, 0);
        if (D_003F736C >= self->end) {
            self->state = 5;
            self->hero->f5A8 = 0xD;
            hero_weapon(self->hero, 5);
        }
    }
}
