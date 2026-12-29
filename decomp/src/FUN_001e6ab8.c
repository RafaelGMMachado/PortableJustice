/* FUN_001e6ab8: construtor de Power::BuffSpeedBurst; carrega os três sons do herói. Nomes são hipóteses. */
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
#ifdef __mips__
asm(".extern D_003F8A28, 4");
asm(".extern D_003F8A2C, 4");
asm(".extern D_003F8A30, 4");
#endif

extern VEnt D_003B8B10[];
/* Nomes dos sons (membros de objetos no C++). */
extern struct { char *p; } D_003F8A28, D_003F8A2C, D_003F8A30;

extern Burst *Power_Buff_construct(Burst *self, Actor *hero, void *power, u8 level, s32 time, char *name);
extern void *lump_get_entry(char *pack, char *name, s32 load);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

Burst *Power_BuffSpeedBurst_construct(Burst *self, Actor *hero, void *power, u8 level, s32 time, f32 speed, f32 animRate, s32 mode,
                    char *name, f32 f34)
{
    Power_Buff_construct(self, hero, power, level, time, name);
    self->vt = D_003B8B10;
    self->end = time;
    self->loop = -1;
    self->speed = speed;
    self->animRate = animRate;
    self->f34 = f34;
    self->hero = hero;
    self->sndStart = 0;
    self->sndLoop = 0;
    self->sndEnd = 0;
    self->age = 0;
    hero->animRate = animRate;
    self->sndStart = lump_get_entry(hero->names[0], D_003F8A28.p, 1);
    self->sndLoop = lump_get_entry(hero->names[0], D_003F8A2C.p, 1);
    self->sndEnd = lump_get_entry(hero->names[0], D_003F8A30.p, 1);
    self->f34 = fmin_(fmax_(self->f34, 0.5f), 1.0f);
    return self;
}
