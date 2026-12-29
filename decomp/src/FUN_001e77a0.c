/* FUN_001e77a0: desenha o brilho de cada esfera viva, branco enquanto pisca. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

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

#define FLASH 0xE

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

extern void *handle_target(Handle *);

extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, void *, s16, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline f32 fclamp(f32 x, f32 lo, f32 hi)
{
    return x > hi ? hi : x < lo ? lo : x;
}

static inline s32 has_orb(Protect *p, s32 i) { return (p->mask >> i) & 1; }

void Power_BuffProtect_v1(Protect *self)
{
    V3 p;
    Orb *e = self->orb;
    u32 c = 0;
    s32 i;

    for (i = 0; i < self->fl.b.count; i++, e++) {
        s32 bit = has_orb(self, i);

        if (bit && !(self->fl.w & FLASH)) {
            f32 t = e->mix;
            u8 r = (s32)fclamp((t * 77.0f + (1.0f - t) * 255.0f) * self->glow, 0.0f, 255.0f);
            u8 g = (s32)fclamp((t * 188.0f + (1.0f - t) * 0.0f) * self->glow, 0.0f, 255.0f);
            u8 b = (s32)fclamp((t * 233.0f + (1.0f - t) * 255.0f) * self->glow, 0.0f, 255.0f);

            c = r | (g << 8) | (b << 16) | ((s32)self->alpha << 24);
        } else if (bit) {
            c = 0xFFFFFFFF;
        }
        if (bit) {
            v3_add(&p, o_pos(handle_target(&self->owner)), &e->v);
            face_sprite_add(&p, 0.0f, e->size, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, c >> 24, e->tex, 0, 2);
        }
    }
}
