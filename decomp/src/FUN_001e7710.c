/* FUN_001e7710: destrutor de Power::BuffProtect: para o som, desfaz o reforço dado ao dono e solta a lista.
   Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Nó de lista de atores (e de controle dos handles). */
typedef struct Node { struct Node *next; s32 f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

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

extern char D_003B89A0[];

extern void *handle_target(Handle *);

extern void list_free_all(Handle *);

extern void FUN_0017b3b0(void *);

extern void FUN_001a4038(s32);

extern void Power_Buff_destroy(Protect *, s32);

extern void Power_GlowOscillator_destroy(void *, s32);

extern void FUN_001f71b8(void *, f32, f32);

void Power_BuffProtect_destroy(Protect *self, s32 flags)
{
    self->vt = D_003B89A0;
    FUN_001a4038(self->sound);
    FUN_001f71b8(handle_target(&self->owner), self->boost, self->boost);
    list_free_all(&self->near);
    Power_GlowOscillator_destroy(self->ring, 2);
    Power_Buff_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
