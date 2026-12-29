/* Comeca a animacao 17 do heroi (ou usa o item, sem ela), guarda a posicao e a velocidade da
 * animacao e vira o heroi contra o movimento. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { u8 pad0[0xC]; VEnt *vt; } Item;
typedef struct { s32 f0; void *anim; } AnimEntry;
typedef struct { f32 time; f32 rate; u8 pad8[0x18]; } Track;
typedef struct { u8 pad0[4]; s8 count; u8 pad5[3]; void *curAnim; u8 padC[0xC]; Track track[1]; } Mixer;
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Hero {
    VEnt *vt;
    u8 pad4[0xA4];
    Mixer mix;          /* 0x0A8 */
    u8 padE0[0x180];
    AnimEntry *anims;   /* 0x260 */
    u8 pad264[0x178];
    s32 f3DC;
    u8 pad3E0[0x34C];
    Item *items[21];    /* 0x72C */
    u8 pad780[4];
    s32 item;
    u8 pad788[4];
    s32 f78C;
} Hero;

typedef struct {
    Hero *hero;
    u8 pad4[0xC];
    u8 f10;
    u8 pad11[3];
    s32 state;          /* 0x14 */
    f32 speed;          /* 0x18 */
    f32 x;              /* 0x1C */
    f32 y;              /* 0x20 */
    V3 vel;             /* 0x24 */
} State;

typedef s32 (*UseFn)(void *, s32);
typedef V3 *(*PosFn)(void *);
typedef void (*MoveFn)(void *, V3 *);
typedef void *(*PtrFn)(void *);
typedef void (*FloatFn)(void *, f32);
typedef void (*VelFn)(void *, Hero *, V3 *);
typedef void (*YawFn)(void *, s16);

extern void FUN_001cd850(Hero *, s32);
extern void FUN_001ca728(Hero *);
extern void FUN_001caf90(Hero *, s32);
extern void FUN_001ca4e8(Hero *, s32);
extern void FUN_001ca648(Hero *);
extern s32 FUN_001c8d40(Hero *, void *);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_001d9660(Hero *);
extern short FUN_00142d70(f32 y, f32 x);
extern f32 sqrtf(f32);

static inline V3 *get_pos(Hero *h) {
    VEnt *e = &h->vt[1];
    return ((PosFn)e->f)((char *)h + e->d);
}

static inline Obj *get_body(Hero *h) {
    VEnt *e = &h->vt[35];
    return ((PtrFn)e->f)((char *)h + e->d);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void PlayerStateKnockBack_v1(State *self)
{
    Hero *h = self->hero;
    void *anim = h->anims[17].anim;
    Mixer *mix = &h->mix;

    if (!anim) {
        Item *it = h->items[h->item];
        VEnt *e = &it->vt[5];

        if (((UseFn)e->f)((char *)it + e->d, 0))
            h->f78C = 0;
        return;
    }
    FUN_001cd850(h, 2);
    FUN_001caf90(self->hero, 0);
    FUN_001ca728(self->hero);
    FUN_001ca4e8(self->hero, 0);
    if (!FUN_001c8d40(self->hero, anim)) {
        if (mix->count >= 5) {
            f32 *t;
            f32 *base = &h->mix.track[0].time;

            h->mix.track[mix->count - 1].rate = -1.0f / 12.0f;
            t = base + (mix->count - 1) * 8; /* 8 floats = uma faixa */
            if (*t > 1.0f)
                *t = 1.0f;
        }
    }
    self->x = get_pos(self->hero)->x;
    self->y = get_pos(self->hero)->y;
    {
        Obj *body = get_body(self->hero);
        VEnt *e = &body->vt[10];

        ((FloatFn)e->f)((char *)body + e->d, 0.0f);
    }
    self->hero->f3DC = 0;
    {
        Hero *p = self->hero;

        if (p->mix.curAnim != p->anims[1].anim) {
            FUN_001ca648(p);
        } else {
            VEnt *e = &p->vt[2];
            char *o = (char *)p + e->d;
            V3 *pos = get_pos(p);
            V3 dest;
            V3 up;

            v3_set(&up, 0.0f, 0.0f, 36.0f);
            v3_add(&dest, pos, &up);
            ((MoveFn)e->f)(o, &dest);
        }
    }
    self->state = 0x12;
    FUN_00106a88(0.1f, mix, anim, 0x803);
    self->f10 = 0;
    {
        Obj *body = get_body(self->hero);
        VEnt *e = &body->vt[6];
        V3 *v = &self->vel;

        ((VelFn)e->f)((char *)body + e->d, self->hero, v);
        self->speed = sqrtf(v->x * v->x + v->y * v->y) * 118.0f;
    }
    {
        s32 yaw = FUN_00142d70(self->vel.y, self->vel.x) + 0x8000;
        Hero *p = self->hero;
        VEnt *e = &p->vt[4];

        ((YawFn)e->f)((char *)p + e->d, yaw);
    }
    FUN_001d9660(self->hero);
}
