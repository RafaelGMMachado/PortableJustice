/* FUN_00296340: atualizacao de um gerenciador (hipotese): tres listas de
 * objetos com contador de vida e um relogio regressivo na tela. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Item {
    void (*fn)(V3 *pos, f32 arg);  /* 0x00 */
    s32 timer;                     /* 0x04 */
    f32 arg;                       /* 0x08 */
    V3 pos;                        /* 0x0C */
    Obj *owner;                    /* 0x18 */
} Item;

typedef struct Trail {
    s32 id;                        /* 0x00 */
    V3 a;                          /* 0x04 */
    V3 b;                          /* 0x10 */
    s32 timer;                     /* 0x1C */
    s32 handle;                    /* 0x20 */
} Trail;

typedef struct Fx {
    s32 timer;                     /* 0x00 */
    char p4[4];
    char name[0x100];              /* 0x08 */
    char dir[0x100];               /* 0x108 */
    u32 kind;                      /* 0x208 */
} Fx;

typedef struct Rtti {
    s16 off;
    s16 pad;
    void *ti;
} Rtti;

typedef struct Anim {
    char p0[0x64C];
    Rtti *rtti;
} Anim;

typedef struct Snd {
    char p0[0x52C];
    s32 id;                        /* 0x52C */
} Snd;

typedef struct Mgr {
    char p0[4];
} Mgr;

typedef struct Self {
    char p0[0x58];
    s32 n_items;                   /* 0x58 */
    s32 n_trails;                  /* 0x5C */
    s32 n_fx;                      /* 0x60 */
    Item *items[100];              /* 0x64 */
    Trail *trails[60];             /* 0x1F4 */
    Fx *fx[10];                    /* 0x2E4 */
    Snd *clock;                    /* 0x30C */
    s16 frames;                    /* 0x310 */
    s16 min;                       /* 0x312 */
    s16 sec;                       /* 0x314 */
} Self;

extern void *D_003F7AE0;
extern Obj *D_003F81D0;
extern struct { u16 v; } D_003FAD52;
extern char D_003F9858[];
extern char D_003F9860[];
extern char D_003F9868[];

extern u32 actor_get_flags(Obj *);
extern void FUN_0017c7e8(void *);
extern void *handle_target(s32 *);
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern void FUN_00392cc8(void *, s32);
extern void *hud_pause_message_show(char *, char *, s32);
extern void FUN_0016ba78(void *, f32);
extern void HUDPauseMessage_type(void);
extern void HUDMessage_type(void);
extern void *lib_dynamic_cast(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern void FUN_00296080(void);
extern void FUN_0016cca0(void *, void (*)(void), s32);
extern void FUN_0016b9f0(void *, s32);
extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c1c8(s32);
extern void FUN_0016b8a0(void *, s32, s32);
extern void *FUN_0016ec38(char *, s32);
extern void FUN_00170c10(void *, s32);
extern void FUN_001488f8(void *, f32, f32, f32, f32, f32, f32, f32, f32, char *);
extern void string_manager_create(void);
extern void FUN_0016b8c8(void *, char *);

static inline V3 *vpos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_addeq(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void *as_emitter(Anim *a)
{
    if (!a)
        return 0;
    return lib_dynamic_cast(a->rtti->ti, HUDPauseMessage_type, 1, (char *)a + a->rtti->off, HUDMessage_type, a);
}

static inline void draw_text(s32 which, void *buf)
{
    VEnt *e;
    Obj *m;

    if (!D_003F81D0)
        string_manager_create();
    m = D_003F81D0;
    e = &m->vt[6];
    ((void (*)(void *, s32, void *))e->fn)((char *)m + e->delta, which, buf);
}

static inline void print_num(void *buf, f32 v, char *fmt, f32 z)
{
    FUN_001488f8(buf, v, z, z, z, z, z, z, z, fmt);
}

void dirty_ParticleEffectQueue_v23(Self *self)
{
    s32 i;
    s32 j;
    s32 k;
    V3 a;
    V3 b;
    V3 c;
    char buf[0x40];

    for (i = 0; i < 100; i++) {
        Item *it = self->items[i];

        if (it) {
            if (--it->timer <= 0) {
                if (self->items[i]->owner && !(actor_get_flags(self->items[i]->owner) & 0x100)
                    && !(actor_get_flags(self->items[i]->owner) & 0x800000)) {
                    V3 *p = vpos(self->items[i]->owner);

                    v3_addeq(&self->items[i]->pos, p);
                }
                self->items[i]->fn(&self->items[i]->pos, self->items[i]->arg);
                FUN_0017c7e8(self->items[i]);
                self->items[i] = 0;
                self->n_items--;
            }
        }
    }
    for (j = 0; j < 60; j++) {
        Trail *t = self->trails[j];

        if (t) {
            s32 *h = &t->handle;

            if (*h) {
                v3_add(&a, &t->a, vpos(handle_target(h)));
                v3_add(&b, &t->b, vpos(handle_target(h)));
                FUN_0018ee58(t->id, &a, &b, 0xFF, -1);
            } else {
                a = t->a;
                c = t->b;
                FUN_0018ee58(t->id, &a, &c, 0xFF, -1);
            }
            if (--self->trails[j]->timer < 0) {
                if (self->trails[j])
                    FUN_00392cc8(self->trails[j], 3);
                self->trails[j] = 0;
                self->n_trails--;
            }
        }
    }
    for (k = 0; k < 10; k++) {
        Fx *f = self->fx[k];

        if (f) {
            if (--f->timer <= 0) {
                void *s = 0;

                switch (self->fx[k]->kind) {
                case 1:
                    s = hud_pause_message_show(self->fx[k]->dir, self->fx[k]->name, 1);
                    FUN_0016ba78(s, -1.0f);
                    break;
                case 0:
                    s = FUN_0016ec38(self->fx[k]->name, 7);
                    break;
                case 2:
                    s = hud_pause_message_show(self->fx[k]->dir, self->fx[k]->name, 1);
                    FUN_0016ba78(s, -1.0f);
                    FUN_0016cca0(as_emitter(s), FUN_00296080, 0);
                    D_003FAD52.v = 9999;
                    FUN_0016b9f0(s, 0);
                    {
                        s32 x = FUN_0019c1a0(0x140);
                        s32 y = FUN_0019c1c8(0x80);

                        FUN_0016b8a0(s, x, y);
                    }
                    break;
                case 3:
                    s = hud_pause_message_show(self->fx[k]->dir, self->fx[k]->name, 2);
                    break;
                case 4:
                    s = FUN_0016ec38(self->fx[k]->name, 5);
                    break;
                case 5:
                    break;
                }
                if (s)
                    FUN_0016b9f0(s, 30);
                FUN_0017c7e8(self->fx[k]);
                self->fx[k] = 0;
                self->n_fx--;
            }
        }
    }
    if (self->clock) {
        if (++self->frames > 60) {
            self->frames = 0;
            if (--self->sec < 0) {
                self->sec = 59;
                self->min--;
            }
            if (self->min < 0) {
                FUN_00170c10(D_003F7AE0, self->clock->id);
                self->clock = 0;
            } else {
                char *p = buf;
                char *fmt = D_003F9858;
                f32 z = 0.0f;

                print_num(p, self->min, fmt, z);
                draw_text(0, p);
                if (self->sec < 10)
                    print_num(p, self->sec, D_003F9860, z);
                else
                    print_num(p, self->sec, fmt, z);
                draw_text(1, p);
                FUN_0016b8c8(self->clock, D_003F9868);
            }
        }
    }
}
