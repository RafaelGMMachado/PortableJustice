/* FUN_001e6ed8: Power::BuffSpeedBurst: tira os rastros que já existem e cria quatro, um por membro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Herói: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VEnt *vt;        /* 0x000 */
    u8 pad004[0x25C];
    char **names;    /* 0x260: pacotes de recursos do personagem */
    u8 pad264[0x104];
    s32 slot;        /* 0x368: índice em D_006C2D60 */
    u8 pad36C[0x70];
    s32 f3DC;        /* 0x3DC */
    u8 pad3E0[0x15C];
    f32 animRate;    /* 0x53C */
    f32 moveRate;    /* 0x540 */
    u8 pad544[0x240];
    s32 state;       /* 0x784 */
    u8 pad788[0xA8];
    void *tint;      /* 0x830 */
} Actor;
/* Registro do herói em jogo (0xB8 bytes). */
typedef struct Hero {
    s32 id;
    u8 pad04[0x7C];
    f32 baseRate;    /* 0x80 */
    f32 speed;       /* 0x84 */
    u8 pad88[0x30];
} Hero;
typedef struct Handle {
    Actor *p;
} Handle;
/* Power::BuffSpeedBurst: velocidade extra por um tempo, com sons, rastros e brilho. */
typedef struct Burst {
    s32 f0;
    Handle target;   /* 0x04 */
    VEnt *vt;        /* 0x08 */
    s32 f0C[5];
    s32 age;         /* 0x20: quadros desde o começo */
    s32 end;         /* 0x24: duração em quadros */
    s32 loop;        /* 0x28: som contínuo, ou -1 */
    f32 speed;       /* 0x2C */
    f32 animRate;    /* 0x30 */
    f32 f34;         /* 0x34 */
    s32 f38;         /* 0x38 */
    Actor *hero;     /* 0x3C */
    void *sndStart;  /* 0x40 */
    void *sndLoop;   /* 0x44 */
    void *sndEnd;    /* 0x48 */
} Burst;

extern Hero D_006C2D60[];

/* Efeito da lista do ator: vtable em +8. */
typedef struct Effect {
    s32 f0;
    Handle target;
    VEnt *vt; /* 0x08 */
} Effect;

extern Actor *handle_target(Handle *h);
extern void *EffectSwoosh_type(void);
extern void FUN_00122e68(void *o, s32 time, s32 a, s32 b, s32 len, s32 r, s32 g, s32 bl, f32 w, f32 x, f32 y, s32 al);

static inline Actor *effects(Actor *o)
{
    VEnt *e = &o->vt[42];
    return ((Actor *(*)(void *))e->f)((char *)o + e->d);
}

/* Rastro da lista de efeitos, ou nulo. */
static inline Effect *find_trail(Actor *l)
{
    VEnt *e = &l->vt[4];
    char *o = (char *)l + e->d;
    return ((Effect *(*)(void *, void *))e->f)(o, EffectSwoosh_type());
}

static inline void destroy(Effect *p)
{
    if (p) {
        VEnt *e = &p->vt[21];
        ((void (*)(void *, s32))e->f)((char *)p + e->d, 3);
    }
}

void FUN_001e6ed8(Burst *self)
{
    Actor *o = handle_target(&self->target);
    Effect *p;

    while ((p = find_trail(effects(o)))) {
        destroy(p);
    }
    FUN_00122e68(o, self->end, 4, 6, 1000, 0x40, 0xF, 0xF, 0.2f, 1.0f, 1.0f, 0x60);
    FUN_00122e68(o, self->end, 5, 7, 1000, 0x40, 0xF, 0xF, 0.2f, 1.0f, 1.0f, 0x60);
    FUN_00122e68(o, self->end, 6, 2, 250, 0x66, 0x66, 0, 0.2f, 1.0f, 1.0f, 0x60);
    FUN_00122e68(o, self->end, 7, 3, 250, 0x66, 0x66, 0, 0.2f, 1.0f, 1.0f, 0x60);
}
