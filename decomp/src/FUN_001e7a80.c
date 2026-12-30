/* FUN_001e7a80: atualização do escudo a cada quadro: decide se acabou, explode no nível 5, leva o referencial até o
   dono, move as esferas e passa o escudo aos aliados por perto. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

/* Efeito preso à lista de um ator. */
typedef struct Item {
    s32 f00, f04;
    void *vt;               /* 0x08 */
    s32 end;                /* 0x0C */
    f32 value;              /* 0x10 */
} Item;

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

#define DONE 0x10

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

/* Lugar de jogador. */
typedef struct Slot { s32 kind; char p04[0x68]; Actor *obj; char p70[0x48]; } Slot;

typedef void *(*PFP)(void *);

extern struct { s32 n; } D_003F736C;

extern struct { u32 n; } D_003F7278;

extern s32 D_003F75AC;

extern s32 D_003F85F8;

extern s64 D_003F7D88;

extern Slot D_006C2D60[];

extern char D_006C3C48[];

extern void *handle_target(Handle *);

extern void list_free_all(Handle *);

extern s64 actor_get_flags(void *);

extern void *Power_BuffProtect_type(void);

extern void FUN_00143180(void *, V3 *, V3 *, f32);

extern void FUN_001252a0(void *, void *, void *, s32);

extern s32 Power_GlowOscillator_v2(void *);

extern void FUN_001e8ac0(Protect *);

extern s32 FUN_001e90a8(Actor *, s32, s32, s32, f32, f32, f32, s32, char *);

#ifdef __mips__
extern s32 FUN_001e6168(void *, V3 *, void *, f32, s32, s32, u16, u16, s32);
#define SPARK(o, p, e, a, b, c, d, k, r) FUN_001e6168(o, p, e, r, a, b, c, d, k)
#else
extern s32 FUN_001e6168(void *, V3 *, void *, s32, s32, u16, u16, s32, f32);
#define SPARK FUN_001e6168
#endif

#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, Handle *, void *, s32, s32, s32);
#define NEARBY(p, r, a, f, d, m, l) FUN_00322348(p, a, r, f, d, m, l, 0, 0, 0, 0)
#else
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, Handle *, void *, s32, s32, s32);
#define NEARBY(p, r, a, f, d, m, l) FUN_00322348(p, r, a, f, d, m, l, 0, 0, 0, 0)
#endif

extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 o_yaw(void *o)
{
    VE *e = VENT(o, 0x18);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 o_rad(void *o)
{
    VE *e = VENT(o, 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 o_height(void *o)
{
    VE *e = VENT(o, 0x38);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

/* Procura na lista de efeitos do ator o que tem a chave dada. */
#define FIND(o, key) ({ \
    char *l_ = vcall(o, 0x150); \
    VE *e_ = VENT(l_, 0x20); \
    char *q_ = l_ + e_->d; \
    ((void *(*)(void *, void *))e_->f)(q_, key); })

static inline void destroy(void *self)
{
    if (self) {
        VE *e = VENT(&((Item *)self)->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void list_free(Handle *h) { list_free_all(h); }

/* Quadros que faltam para acabar. */
static inline u32 remaining(Protect *p)
{
    s32 end = p->start + p->time;

    if (end < D_003F736C.n)
        return 0;
    return end - D_003F736C.n;
}

static inline void sub_pose(Sub *s, V3 *p, V3 *d)
{
    V3 a = *p;
    V3 b = *d;

    FUN_00143180(s->mat, &a, &b, 1.0f);
}

/* Lista de atores no quadro do chamador (ocupa uma vaga de 16 bytes). */
typedef struct Hits { Handle h; s32 pad[2]; } Hits;

s32 Power_BuffProtect_v2(Protect *self)
{
    V3 pos;
    Hits hits;
    V3 at, up;
    s32 i;

    if (D_003F75AC) {
        for (i = 0; i < D_003F85F8; i++) {
            if (D_006C2D60[i].obj && D_006C2D60[i].kind == 6
                && ((actor_get_flags(D_006C2D60[i].obj) & 0x800000) || D_006C2D60[i].obj->state == 12)) {
                destroy(self);
                return 0;
            }
        }
    }
    if (self->level == 5) {
        if (!self->mask) {
            f32 r = 75.0f;
            Actor *o;
            Node *n;

            pos = *o_pos(handle_target(&self->owner));
            pos.z += o_height(handle_target(&self->owner)) * 0.5f;
            o = handle_target(&self->owner);
            SPARK(o, &pos, D_006C3C48, 20, 1, 0, 0xFFFE, 1, r);
            hits.h.p = 0;
            at = *o_pos(handle_target(&self->owner));
            NEARBY(&at, r, o_yaw(handle_target(&self->owner)), -1.0f, 0.0f, (s64)0x8000 << 21, &hits.h);
            for (n = hits.h.p; n; n = n->next) {
                Actor *t = n->obj;

                if (t) {
                    FUN_00163408(self->burst, self->burst, t, o, 0x10000000, 0, 0, 0, 0);
                    FUN_001252a0(o, t, 0, 0);
                }
            }
            self->fl.b.done = 1;
            list_free(&hits.h);
        } else {
            Power_GlowOscillator_v2(self->ring);
        }
    }
    if (!self->fl.b.on || (!self->mask && (self->fl.w & DONE)) || !remaining(self)
        || (actor_get_flags(handle_target(&self->owner)) & 0x800000)) {
        destroy(self);
        return 0;
    }
    pos = *o_pos(handle_target(&self->owner));
    v3_set(&up, 0.0f, 1.0f, 0.0f);
    sub_pose(&self->sub, &pos, &up);
    if (self->time - remaining(self) < 20)
        self->alpha += 1.6f;
    else if (remaining(self) < 20)
        self->alpha -= 1.6f;
    {
        s64 old = D_003F7D88;

        D_003F7D88 = 0x40820200;
        up = *o_pos(handle_target(&self->owner));
        {
            s32 yaw = o_yaw(handle_target(&self->owner));

            NEARBY(&up, o_rad(handle_target(&self->owner)) * 4.0f, yaw, -1.0f, 0.0f, (s64)0x8000 << 20,
                         &self->near);
        }
        D_003F7D88 = old;
    }
    FUN_001e8ac0(self);
    {
        Node *n;

        n = self->near.p;
        while (n) {
            Actor *t = n->obj;

            if ((actor_get_flags(t) & 0x100000) && !FIND(t, Power_BuffProtect_type())) {
                FUN_001e90a8(t, self->f0C, self->level, remaining(self), self->total, self->burst, self->boost,
                             self->fade - D_003F736C.n, 0);
                n = n->next;
            } else {
                n = n->next;
            }
        }
    }
    list_free_all(&self->near);
    return 1;
}
