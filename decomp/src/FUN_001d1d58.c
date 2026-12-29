#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 delta; s16 index; void (*fn)(void); } VEnt;
typedef struct { f32 x, y, z; s32 pad; } V3;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Sm { u8 pad0[0xC]; VEnt *vt; } Sm;
typedef struct { f32 cur, rate; } Gauge;
typedef struct { Gauge g[2]; u8 pad10[4]; s16 state; u8 pad16[0xA]; } Slot;
typedef struct Hero {
    VEnt *vt;
    u8 pad4[0xA8];
    s8 count;
    u8 padAD[0xB];
    Slot slots[1];
    u8 padD8[0x368 - 0xD8];
    s32 player;
    u8 pad36C[0x3DC - 0x36C];
    s32 flying;
    u8 pad3E0[0x72C - 0x3E0];
    Sm *sm[22];
    s32 cur;
    u8 pad788[4];
    s32 pending;
} Hero;
typedef struct Self { Hero *hero; u8 pad4[0xC]; s32 active; } Self;
typedef struct Pad { u8 pad0[0xC]; u32 buttons; } Pad;

typedef Obj *(*FnObj)(void *);
typedef V3 (*FnPos)(void *);
typedef void (*FnPosO)(V3 *, void *);
typedef f32 (*FnF)(void *);
typedef void (*FnSpawn)(void *, Hero *, V3 *);
typedef s32 (*FnCan)(void *, s32);

asm(".extern D_003F736C, 4");
extern s32 D_003F736C;
asm(".extern D_003FAD00, 16");
/* Declarada com 2 elementos so para o compilador emitir la; indice e o numero do jogador. */
extern u32 D_003FAD00[2];
s32 FUN_00186828(Hero *, V3 *, s32, s32, s32, s32);

static inline Obj *hero_obj(Hero *h) {
    VEnt *e = &h->vt[35];
    return ((FnObj)e->fn)((char *)h + e->delta);
}

static inline f32 obj_height(Obj *o) {
    VEnt *e = &o->vt[9];
    return ((FnF)e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static inline f32 fminf_(f32 a, f32 b) {
#ifdef __mips__
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}

static inline void slot_rate(Hero *h, s32 i, f32 r) {
    h->slots[i].g[1].rate = r;
    h->slots[i].g[0].rate = r;
}

static inline f32 slot_value(Hero *h, s32 i) {
    return fminf_(h->slots[i].g[0].cur, h->slots[i].g[1].cur);
}

static inline void slot_set(Hero *h, s32 i, f32 v) {
    h->slots[i].g[1].cur = v;
    h->slots[i].g[0].cur = v;
}

static inline void hero_pos(V3 *out, Hero *h) {
    Obj *o = hero_obj(h);
    VEnt *e = &o->vt[5];
    ((FnPosO)e->fn)(out, (char *)o + e->delta);
}

static inline s32 drained(Self *self) {
    s32 i;
    f32 sum;
    Hero *h = self->hero;
    s32 r = h->count == 4;
    if (r) return r;
    sum = 0.0f;
    for (i = 4; i < h->count; i++) {
        slot_rate(h, i, -1.0f / 6.0f);
        sum += slot_value(self->hero, i);
        h = self->hero;
    }
    if (sum < 0.1f) r = 1;
    return r;
}

static inline void request(Hero *h, s32 state) {
    Sm *m = h->sm[h->cur];
    VEnt *e = &m->vt[5];
    if (((FnCan)e->fn)((char *)m + e->delta, state)) h->pending = state;
}

void PlayerStateBlocking_v3(Self *self, Pad *pad) {
    V3 pos, a, off, b;
    V3 *pa;
    V3 *pb;
    {
        Obj *o = hero_obj(self->hero);
        VEnt *e = &o->vt[6];
        char *p = (char *)o + e->delta;
        hero_pos(pa = &a, self->hero);
        v3_set(&off, 0.0f, 0.0f, obj_height(hero_obj(self->hero)));
        v3_add(&pos, &a, &off);
        ((FnSpawn)e->fn)(p, self->hero, &pos);
    }
    hero_pos(&pos, self->hero);
    if (FUN_00186828(self->hero, &pos, 0, 0, 0, 0) & 3) {
        Obj *o = hero_obj(self->hero);
        VEnt *e = &o->vt[6];
        char *p = (char *)o + e->delta;
        hero_pos(pa, self->hero);
        hero_pos(pb = &b, self->hero);
        pos.x = a.x;
        pos.y = b.y;
        pos.z = 0.0f;
        ((FnSpawn)e->fn)(p, self->hero, &pos);
    }
    if (self->active) {
        if (drained(self)) {
            Hero *h = self->hero;
            if (h->flying == 0) {
                request(h, 0);
            } else {
                request(h, 8);
            }
        }
    } else if (D_003F736C & 1) {
        Hero *h = self->hero;
        if (!(pad->buttons & D_003FAD00[h->player])) {
            s32 i;
            for (i = 4; i < self->hero->count; i++) {
                f32 v;
                v = slot_value(self->hero, i);
                self->hero->slots[i].state = 4;
                v = fminf_(1.0f, v);
                slot_set(self->hero, i, v);
                slot_rate(self->hero, i, -1.0f / 6.0f);
            }
            self->active = 1;
        }
    }
}
