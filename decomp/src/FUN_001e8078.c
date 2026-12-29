/* FUN_001e8078: o escudo absorve um golpe: a cada perOrb de dano estoura a esfera mais próxima do agressor;
   só o que passa da última chega ao dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de lista de atores (e de controle dos handles). */
typedef struct Node { struct Node *next; s32 f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x780];
    s32 state;              /* 0x784 */
} Actor;

/* Referencial das partículas: em uso, número e matriz 3x4. */
typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;

/* Uma esfera do escudo. */
typedef struct Orb {
    V3 v;                   /* 0x00: posição em relação ao dono */
    void *tex;              /* 0x0C */
    f32 spin;               /* 0x10: rad/s */
    f32 rise;               /* 0x14: unidades/s */
    f32 size;               /* 0x18 */
    f32 mix;                /* 0x1C: mistura das duas cores, 0 a 1 */
    f32 mixStep;            /* 0x20 */
} Orb;

typedef union Flags {
    struct {
        u32 on : 1;
        u32 flash : 3;      /* quadros em que pisca depois de um golpe */
        u32 done : 1;
        u32 pad5 : 3;
        u32 count : 4;
    } b;
    u32 w;                  /* os testes são feitos na palavra inteira */
} Flags;

/* Power::BuffProtect */
typedef struct Protect {
    s32 f00;
    Handle owner;           /* 0x004 */
    void *vt;               /* 0x008 */
    s32 f0C;
    s32 time;               /* 0x010: duração, em quadros */
    s32 start;              /* 0x014 */
    u8 level;               /* 0x018 */
    s32 f1C;
    f32 total;              /* 0x020: dano que o escudo absorve */
    f32 burst;              /* 0x024: dano da explosão final */
    f32 boost;              /* 0x028 */
    s32 fade;               /* 0x02C: quadro em que o brilho começa a cair */
    s32 sound;              /* 0x030 */
    Orb orb[14];            /* 0x034 */
    s16 mask;               /* 0x22C: esferas vivas */
    Sub sub;                /* 0x230 */
    Flags fl;               /* 0x268 */
    f32 alpha;              /* 0x26C */
    f32 glow;               /* 0x270 */
    f32 glowStep;           /* 0x274 */
    f32 taken;              /* 0x278 */
    f32 radius;             /* 0x27C */
    s32 ring[13];           /* 0x280 */
    Handle near;            /* 0x2B4: lista dos atores por perto */
    f32 perOrb;             /* 0x2B8 */
} Protect;

/* Golpe recebido. */
typedef struct Hit { s32 f0; Handle from; f32 damage; } Hit;

extern void *handle_target(Handle *);

extern void FUN_001e8348(Protect *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline s32 no_bit(u16 m, s32 i) { return !(((s16)m >> i) & 1); }

#define no_orb(p, i) no_bit((p)->mask, i)

/* Índice da primeira esfera viva. */
static inline s32 first_orb(u16 m)
{
    s32 i = 0;

    while (no_bit(m, i))
        i++;
    return i;
}

/* Só resta uma esfera? */
static inline s32 one_left(u16 m)
{
    s32 v = (s16)m;

    if (!v)
        return 0;
    return ((v - 1) & v) == 0;
}

void Power_BuffProtect_v3(Protect *self, Hit *hit)
{
    V3 from, pos, d, w;
    Actor *src;
    s32 i, idx;

    if (!self->mask)
        return;
    self->taken += hit->damage;
    src = handle_target(&hit->from);
    v3_set(&from, 0.0f, 0.0f, 0.0f);
    self->fl.b.flash = 5;
    pos = *o_pos(handle_target(&self->owner));
    if (src)
        from = *o_pos(src);
    while (self->taken >= self->perOrb) {
        if (one_left(self->mask)) {
            hit->damage = self->taken - self->perOrb;
            self->taken -= self->perOrb;
            FUN_001e8348(self, first_orb(self->mask));
            return;
        }
        if (src) {
            f32 min = 1e11f;

            idx = -1;
            for (i = 0; i < self->fl.b.count; i++) {
                if (!no_orb(self, i)) {
                    f32 q;

                    v3_add(&w, &pos, &self->orb[i].v);
                    v3_sub(&d, &w, &from);
                    q = v3_dot(&d, &d);
                    if (q < min) {
                        min = q;
                        idx = i;
                    }
                }
            }
            FUN_001e8348(self, idx);
        } else {
            FUN_001e8348(self, first_orb(self->mask));
        }
        self->taken -= self->perOrb;
    }
    hit->damage = 0.0f;
}
