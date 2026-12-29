/* FUN_002ef740: mantem os jogadores dentro dos limites: monta tres pontos de borda na primeira
 * vez e, se um jogador passar de algum deles, arma um temporizador. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef V3 *(*PFV)(void *);

typedef struct Actor {
    char *vt;
} Actor;

typedef struct Player {
    Actor *actor;           /* 0x00 */
    char pad4[0xB4];
} Player;

typedef struct Players {
    char pad0[0x6C];
    Player p[2];            /* 0x6C */
} Players;

typedef struct Obj {
    char pad0[0x48C];
    s32 state;              /* 0x48C */
    char pad490[8];
    V3 pos;                 /* 0x498 */
    char pad4A4[0x40];
    s32 timer[2];           /* 0x4E4 */
    char pad4EC[0xC];
    s32 f4F8;               /* 0x4F8 */
    s32 inside;             /* 0x4FC */
} Obj;

extern Players D_006C2D60;
extern V3 D_006CC780;
extern V3 D_006CC790;
extern V3 D_006CC7A0;
extern s32 D_003FBCE8;
extern s32 D_003FBCEC;
extern s32 D_003FBCF0;
#ifdef __mips__
asm(".extern D_003FBCE8, 4");
asm(".extern D_003FBCEC, 4");
asm(".extern D_003FBCF0, 4");
#endif
extern s64 actor_get_flags(void *);
extern void FUN_002ef9d8(Obj *);

static inline V3 *actor_pos(Actor *a)
{
    struct VE *e = (struct VE *)(a->vt + 8);

    return ((PFV)e->f)((char *)a + e->d);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3add(V3 *d, V3 *a, V3 *b)
{
    v3set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline Players *players(void)
{
    return &D_006C2D60;
}

static inline void plane_init(V3 *d, V3 *pos, f32 x, f32 y, f32 z)
{
    V3 off;

    v3set(&off, x, y, z);
    v3add(d, pos, &off);
}

void FUN_002ef740(Obj *self)
{
    s32 i;

    if (self->state != 0xB) {
        if (self->f4F8) {
            self->inside = 0;
        } else {
            self->inside = 1;
        }
        i = 0;
    next_player:
        {
            Player *pa = players()->p;
            Player *pl = &pa[i];
            f32 dx0, dx1, dy;
            /* dy serve de zero para os offsets e depois recebe a diferenca: exigido pelo match */
            dy = 0.0f;

            if (actor_get_flags(pl->actor) & 0x800000) {
                goto skip;
            }
            if (!D_003FBCE8) {
                plane_init(&D_006CC780, &self->pos, 500.0f, dy, dy);
                D_003FBCE8 = 1;
            }
            if (!D_003FBCEC) {
                plane_init(&D_006CC790, &self->pos, -500.0f, dy, dy);
                D_003FBCEC = 1;
            }
            if (!D_003FBCF0) {
                plane_init(&D_006CC7A0, &self->pos, dy, -500.0f, dy);
                D_003FBCF0 = 1;
            }
            dx0 = D_006CC780.x - actor_pos(pl->actor)->x;
            dx1 = D_006CC790.x - actor_pos(pl->actor)->x;
            dy = D_006CC7A0.y - actor_pos(pl->actor)->y;
            if (dx0 < 0.0f || dx1 > 0.0f || dy > 0.0f) {
                self->inside = 0;
                if (self->state != 9) {
                    if (self->timer[i] <= 0) {
                        self->timer[i] = 0x5A;
                    }
                }
            }
        skip:;
        }
        if (++i < 2) {
            goto next_player;
        }
        FUN_002ef9d8(self);
    }
}
