/* FUN_001f1168 (EffectTimestop): construtor: zera os 32 alvos e calcula o raio maximo pela tabela do poder.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;
typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Power { char p00[0xC]; Def *def; } Power;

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

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
extern char D_003F8980[];
extern char *D_003A9DE8[];
extern char D_003B8490[];
extern void Effect_construct(Self *, Actor *);
extern void handle_set(Handle *, void *);
static inline void h_ctor(Handle *h) { h->p = 0; handle_set(h, 0); }
extern Power *FUN_001d2720(void *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

Self *Power_EffectTimestop_construct(Self *self, Actor *o, s32 power, s32 duration, f32 f3C)
{
    Handle *h;
    s32 n;
    Info *info;

    Effect_construct(self, o);
    self->vt = D_003B8490;
    v3_zero(&self->pos);
    self->power = power;
    self->duration = duration;
    self->sound = -1;
    h = self->target;
    n = 31;
    do {
        h_ctor(h);
        h++;
        n--;
    } while (n != -1);
    self->o = o;
    self->state = 0;
    self->timer = 0;
    self->end = 30;
    info = &FUN_001d2720(o->powers)->def->info;
    self->maxRadius = FUN_001ac028(0, info->kind, info, D_003F8980, D_003A9DE8[(u8)power]) * 12.0f;
    self->radius = 0.0f;
    self->height = 400;
    self->f3C = f3C;
    return self;
}
