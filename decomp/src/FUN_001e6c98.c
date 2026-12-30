/* FUN_001e6c98: Power::BuffSpeedBurst, atualização por quadro: acelera em 30 quadros, toca os sons e pisca no fim. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

extern void FUN_001e6ed8(Burst *self);
extern s64 actor_get_flags(void *o);
extern s32 FUN_001a43f8(void *sound, Actor *at, f32 volume);
extern void FUN_001a36b8(s32 sound);
extern void FUN_001a4038(s32 sound);
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern s32 FUN_001f62b0(void *tint, u32 color);

static inline void destroy(Burst *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

static inline void flash(Burst *self, s32 on)
{
    if (on) {
        FUN_001f62b0(self->hero->tint, 0x104040FF);
    } else {
        FUN_001f62b0(self->hero->tint, 0x10FFFFFF);
    }
}

s32 Power_BuffSpeedBurst_v2(Burst *self)
{
    s32 fade = self->end - 60;

    if (self->age == 0) {
        FUN_001e6ed8(self);
    }
    if (actor_get_flags(self->hero) & 0x800000) {
        destroy(self);
    } else if (++self->age > self->end) {
        if (self->sndEnd) {
            FUN_001a43f8(self->sndEnd, self->hero, 1.0f);
            self->sndEnd = 0;
        }
        destroy(self);
    } else {
        if (self->hero->state == 1) {
#ifdef __mips__
            FUN_001f4d80(self->hero, 0.0f, 100.0f, 0.0f, self->hero->f3DC, 1, (s64)0x8000 << 21, 0);
#else
            FUN_001f4d80(self->hero, self->hero->f3DC, 1, (s64)0x8000 << 21, 0, 0.0f, 100.0f, 0.0f);
#endif
        }
        if (self->age < 30) {
            if (self->sndStart) {
                FUN_001a43f8(self->sndStart, self->hero, 1.0f);
                self->sndStart = 0;
            }
            D_006C2D60[self->hero->slot].speed = (self->speed - 1.0f) * ((f32)self->age / 30.0f) + 1.0f;
            flash(self, self->age % 5);
        } else if (self->age > fade) {
            if (self->loop != -1) {
                FUN_001a4038(self->loop);
                self->loop = -1;
            }
            flash(self, self->age & 1);
        } else if (self->sndLoop) {
            self->loop = FUN_001a43f8(self->sndLoop, self->hero, 1.0f);
            FUN_001a36b8(self->loop);
            self->sndLoop = 0;
        }
    }
    return 1;
}
