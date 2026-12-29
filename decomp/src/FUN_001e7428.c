/* FUN_001e7428: construtor de Power::BuffProtect: monta as esferas, carrega as texturas na primeira vez,
   reforça o dono e toca o som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8A38, 4");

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

/* Os oito bits de baixo de Flags: o construtor os escreve por byte. */
typedef struct FlagsLow { u8 on : 1; u8 flash : 3; u8 done : 1; u8 pad5 : 3; } FlagsLow;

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

extern char D_003B89A0[];

extern char D_003D9900[];

extern void *D_003A9E00[4];

extern char D_003F8A18[];

extern char *D_003F8A38;

extern struct { s32 n; } D_003F736C;

extern struct { u32 n; } D_003F7278;

extern void *handle_target(Handle *);

extern void *lump_get_entry(void *, char *, s32);

extern void *lib_memset(void *, s32, s32);

extern s32 lib_sprintf(char *, char *, ...);

extern void FUN_00383760(Sub *, V3 *, V3 *);

extern s32 FUN_001a43f8(void *, void *, f32);

extern void FUN_001a36b8(s32);

extern void *FUN_001c0498(s32);

extern Protect *Power_Buff_construct(Protect *, Actor *, s32, u8, s32, char *);

extern void FUN_001f7078(Actor *, f32, f32, f32);

extern void FUN_001e85f8(Protect *);

extern Protect *Power_BuffProtect_construct(Protect *, Actor *, s32, u8, u32, f32, f32, f32, s32, char *);

extern void *Power_GlowOscillator_construct(void *, void *, u32, s32, s32, s32, s32, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline s32 level_of(Protect *p) { return p->level; }

static inline void sub_zero(Sub *s)
{
    s->on = 0;
    s->id = 0;
    lib_memset(s->mat, 0, 0x30);
}

static inline void sub_aim(Sub *s, V3 *a, V3 *b) { FUN_00383760(s, a, b); }

static inline void orbs_zero(Orb *o)
{
    s32 n = 13;

    do {
        v3_set(&o->v, 0.0f, 0.0f, 0.0f);
        n--;
        o++;
    } while (n != -1);
}

Protect *Power_BuffProtect_construct(Protect *self, Actor *actor, s32 a2, u8 level, u32 frames, f32 total, f32 burst, f32 boost,
                      s32 fade, char *name)
{
    V3 a, b;
    char buf[0x20];
    s32 i;

    Power_Buff_construct(self, actor, a2, level, frames, name);
    self->vt = D_003B89A0;
    self->total = total;
    self->burst = burst;
    self->boost = boost;
    self->fade = fade;
    self->sound = -1;
    orbs_zero(self->orb);
    self->mask = 0;
    sub_zero(&self->sub);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    sub_aim(&self->sub, &a, &b);
    ((FlagsLow *)&self->fl)->on = 1;
    ((FlagsLow *)&self->fl)->flash = 0;
    ((FlagsLow *)&self->fl)->done = 0;
    self->alpha = 0.0f;
    self->glow = 1.0f;
    self->glowStep = 0.05f;
    self->taken = 0.0f;
    Power_GlowOscillator_construct(self->ring, actor, 0xFFE99C29, 1, 7, 1, 1, 0.3f);
    self->near.p = 0;
    self->fade += D_003F736C.n;
    if (!D_003A9E00[0]) {
        for (i = 0; i < 4; i++) {
            lib_sprintf(buf, D_003D9900, i + 1);
            D_003A9E00[i] = lump_get_entry(D_003F8A18, buf, 1);
        }
    }
    FUN_001e85f8(self);
    self->perOrb = self->total / (f32)(s32)self->fl.b.count;
    FUN_001f7078(actor, self->boost, (f32)frames * 0.016666668f, self->boost);
    if (level_of(self) < 5)
        self->fl.b.done = 1;
    self->sound = FUN_001a43f8(lump_get_entry(FUN_001c0498(6), D_003F8A38, 1), handle_target(&self->owner), 1.0f);
    FUN_001a36b8(self->sound);
    return self;
}
