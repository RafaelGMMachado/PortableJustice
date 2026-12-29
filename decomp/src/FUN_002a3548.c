/* FUN_002a3548: atualiza um item flutuante: enquanto cai, integra a queda; parado, oscila e
 * avisa o jogador mais proximo quando ele chega perto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef V3 *(*PFV)(void *);

typedef struct Actor { char *vt; } Actor;

typedef struct Player {
    Actor *actor;
    char pad4[0xB4];
} Player;

typedef struct Players {
    char pad0[0x6C];
    Player p[2];            /* 0x6C */
} Players;

typedef struct Obj {
    char *vt;               /* 0x00 */
    char pad4[0x84];
    V3 base;                /* 0x88 */
    f32 vel;                /* 0x94 */
    s32 falling;            /* 0x98 */
} Obj;

extern Players D_006C2D60;
extern s32 D_003F736C;
#ifdef __mips__
asm(".extern D_003F736C, 4");
#endif
extern s32 FUN_00181f50(Obj *, s32);
extern f32 FUN_00142d50(s32);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline V3 *vpos(void *o)
{
    struct VE *e = VENT(o, 8);

    return ((PFV)e->f)((char *)o + e->d);
}

static inline void vmove(Obj *o, V3 *p)
{
    struct VE *e = VENT(o, 0x10);

    ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p);
}

static inline s32 vframe(Obj *o)
{
    struct VE *e = VENT(o, 0x18);

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void vsetframe(Obj *o, s16 f)
{
    struct VE *e = VENT(o, 0x20);

    ((void (*)(void *, s16))e->f)((char *)o + e->d, f);
}

static inline void vhit(Obj *o, s32 k, Actor *a)
{
    struct VE *e = VENT(o, 0xD0);

    ((void (*)(void *, s32, Actor *))e->f)((char *)o + e->d, k, a);
}

static inline Players *players(void)
{
    return &D_006C2D60;
}

static inline f32 dist2(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return __builtin_sqrtf(dx * dx + dy * dy);
}

void JLH_Collectible_v23(Obj *self)
{
    V3 pos;

    if (!FUN_00181f50(self, 600)) {
        return;
    }
    if (self->falling) {
        f32 v;

        pos = *vpos(self);
        v = self->vel;
        pos.z += v * (1.0f / 60.0f);
        self->vel = v - 500.0f * (1.0f / 60.0f);
        if (pos.z < self->base.z) {
            self->falling = 0;
        } else {
            vmove(self, &pos);
        }
    } else {
        f32 best = 99999.0f;
        Actor *found = 0;
        s32 i;
        f32 r;
        s32 f;

        r = FUN_00142d50(D_003F736C * 1500);
        pos = self->base;
        pos.z += r * 5.0f;
        vmove(self, &pos);
        f = vframe(self) + 500;
        if (f > 0xFFFE) {
            f = 0;
        }
        vsetframe(self, f);
        for (i = 0; i < 2; i++) {
            Player *pa = players()->p;
            Player *pl = &pa[i];

            if (pl->actor) {
                V3 *a = vpos(self);
                f32 d = dist2(a, vpos(pl->actor));

                if (d < best) {
                    found = pl->actor;
                    best = d;
                }
            }
        }
        if (found && best < 12.0f) {
            vhit(self, 0, found);
        }
    }
}
