/* FUN_001e90a8: dá o escudo a um ator; se ele já tem um, renova o tempo e fica com os maiores valores.
   Nomes são hipóteses. */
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

typedef void *(*PFP)(void *);

extern void *FUN_0017b380(s32);

extern void *Power_BuffProtect_type(void);

extern void *Power_EffectMirrorImage_type(void);

extern s32 FUN_001e68d8(Protect *, u8);

extern void FUN_001e6930(Protect *, s32);

extern void FUN_001e85f8(Protect *);

extern s32 FUN_001e90a8(Actor *, s32, s32, s32, f32, f32, f32, s32, char *);

extern Protect *Power_BuffProtect_construct(Protect *, Actor *, s32, u8, u32, f32, f32, f32, s32, char *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return ((PFP)e->f)((char *)o + e->d);
}

/* Procura na lista de efeitos do ator o que tem a chave dada. */
#define FIND(o, key) ({ \
    char *l_ = vcall(o, 0x150); \
    VE *e_ = VENT(l_, 0x20); \
    char *q_ = l_ + e_->d; \
    ((void *(*)(void *, void *))e_->f)(q_, key); })

static inline s32 list_add(void *l, void *p)
{
    VE *e = VENT(l, 0x10);
    return ((s32 (*)(void *, void *))e->f)((char *)l + e->d, p);
}

static inline void destroy(void *self)
{
    if (self) {
        VE *e = VENT(&((Item *)self)->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

s32 FUN_001e90a8(Actor *o, s32 a1, s32 level, s32 frames, f32 total, f32 burst, f32 boost, s32 fade, char *name)
{
    Protect *p, *q;
    s32 i;

    if (FIND(o, Power_EffectMirrorImage_type()))
        return 0;
    p = FIND(o, Power_BuffProtect_type());
    if (p) {
        if (p->level != level) {
            FUN_001e68d8(p, level);
            FUN_001e85f8(p);
        } else {
            for (i = 0; i < p->fl.b.count; i++)
                p->mask |= 1 << i;
        }
        p->fade += frames;
        p->total = fmax_s(p->total, total * 0.01f);
        p->burst = fmax_s(p->burst, burst * 0.01f);
        p->boost = fmax_s(p->boost, boost * 0.01f);
        FUN_001e6930(p, p->time + frames);
        return 0;
    }
    q = Power_BuffProtect_construct(FUN_0017b380(0x2BC), o, a1, level, frames, total, burst, boost, fade, name);
    if (list_add(vcall(o, 0x150), q))
        return 1;
    destroy(q);
    return 0;
}
