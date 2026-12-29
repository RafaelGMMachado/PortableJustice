/* Escolhe como alvo (handle em self+4) um jogador vivo dentro do alcance do ator. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    s32 f0;
    void *h;                /* 0x04 */
} Self;

typedef struct Player {
    char pad0[0x6C];
    Obj *obj;               /* 0x6C */
    char pad70[0x48];
} Player;                   /* 0xB8 */

extern Player D_006C2D60[];
extern s32 D_003F85F8;

extern s64 actor_get_flags(void *);
extern void handle_set(void *, void *);

static inline Obj *vget(Obj *o, s32 slot)
{
    VEnt *e = &o->vt[slot];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->d);
}

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->d);
}

static inline f32 get_radius(Obj *o)
{
    VEnt *e = &o->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)o + e->d);
}

void FUN_002bad78(Self *self, Obj *actor)
{
    Obj *p = vget(vget(actor, 36), 13);
    V3 a = *get_pos(actor);
    f32 range;
    s32 i;

    handle_set(&self->h, 0);
    range = get_radius(p);
    range *= range;
    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].obj && !(actor_get_flags(D_006C2D60[i].obj) & 0x800000)) {
            V3 b = *get_pos(D_006C2D60[i].obj);
            f32 dx = a.x - b.x;
            f32 dy = a.y - b.y;
            f32 d = dx * dx + dy * dy;
            f32 r = get_radius(D_006C2D60[i].obj);

            if (d - r * r < range) {
                handle_set(&self->h, D_006C2D60[i].obj);
            }
        }
    }
}
