/* FUN_001f1440 (EffectTimestop): preparo: particulas nas duas maos e, no fim do tempo, poe a esfera a frente
   do dono e toca o som. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F8A78, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
#define ANG(o) vint(o, 0x18)
#define DRAWER(o) vptr(o, 0x138)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
extern char *D_003F8A78;
extern V3 D_004D5838;
extern char D_006C4068[];
extern void *handle_target(void *);
extern void FUN_001f1440(Self *);
extern char *FUN_001c0498(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, s32, f32);

void FUN_001f1440(Self *self)
{
    V3 a;
    V3 b;
    V3 pos;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    {
        void *skel = vptr(DRAWER(self->o), 0x10);

        pos = *POS(self->o);
        FUN_0017e2c0(skel, &pos, ANG(self->o), self->o->anim, 1, &a, 0, 1.0f);
    }
    {
        void *skel = vptr(DRAWER(self->o), 0x10);

        pos = *POS(self->o);
        FUN_0017e2c0(skel, &pos, ANG(self->o), self->o->anim, 0, &b, 0, 1.0f);
    }
    particle_add(D_006C4068, &a, &D_004D5838, 0.0f);
    particle_add(D_006C4068, &b, &D_004D5838, 0.0f);
    if (self->timer > self->end) {
        V3 d;

        self->timer = 0;
        v3_sub(&d, &a, &b);
        v3_add(&pos, &a, &d);
        self->pos = pos;
        self->state = 1;
        self->end = self->duration + 120;
        self->pos.z -= 25.0f;
        self->sound = FUN_001a43f8(lump_get_entry(FUN_001c0498(6), D_003F8A78, 1), handle_target(&self->owner), 1.0f);
        FUN_001a36b8(self->sound);
    }
}
