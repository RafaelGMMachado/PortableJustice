/* FUN_0021f908 (SpellFireBlast): fase da rajada: avança o fogo, leva a luz para o meio e, quando ele bate em
   alguém ou no chão, explode. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **bank;            /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* luz ligada na grade do cenário */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellFireBlast (nome do RTTI) */
typedef struct FireBlast {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 rajada */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    s32 charge;             /* 0x3C: quadros de carga */
    s32 yaw;                /* 0x40 */
    V3 dir;                 /* 0x44 */
    V3 handL;               /* 0x50 */
    V3 handR;               /* 0x5C */
    V3 a;                   /* 0x68 */
    V3 b;                   /* 0x74 */
    Light light;            /* 0x80 */
} FireBlast;

typedef struct Forced { s32 n; } Forced;

typedef void (*PFV)(void *);

extern char *D_003A9E38[];
extern V3 D_004D5838;
extern Forced D_003F7F60;
extern char D_003F8CA0[];

extern void FUN_0021fb50(FireBlast *, f32);
extern void FUN_00173298(Light *);
extern s32 spell_fire_blast_hit(FireBlast *, V3 *);
#ifdef __mips__
extern void FUN_00156ab8(V3 *, f32, V3 *, s32, s32);
#else
extern void FUN_00156ab8(V3 *, V3 *, s32, s32, f32);
#endif
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_00220f00(FireBlast *, V3 *);

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FireBlast *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_inc(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_dec(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }

/* min.s por asm, como no jogo */
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

void FUN_0021f908(FireBlast *self)
{
    V3 mid;
    V3 t;

    if (self->time < self->end) {
        FUN_0021fb50(self, (f32)self->time / (f32)self->end);
        v3_sub(&t, &self->b, &self->a);
        v3_add(&mid, &self->a, &t);
        self->light.pos = mid;
        FUN_00173298(&self->light);
        if (spell_fire_blast_hit(self, &mid)) {
            s32 lv;
            f32 k;
            char *snd;
            char **tab = D_003A9E38;

            self->time = self->end;
            lv = get_level(self);
            k = fmin_s(5.0f, (f32)lv * 2.5f);
            if (lv < 4) {
                snd = tab[0];
#ifdef __mips__
                FUN_00156ab8(&mid, k, &D_004D5838, 0, 20);
#else
                FUN_00156ab8(&mid, &D_004D5838, 0, 20, k);
#endif
            } else {
                f32 h = k * 0.75f;

                snd = tab[1];
                t = self->a;
#ifdef __mips__
                FUN_00156ab8(&t, h, &D_004D5838, 0, 15);
#else
                FUN_00156ab8(&t, &D_004D5838, 0, 15, h);
#endif
                t = self->b;
#ifdef __mips__
                FUN_00156ab8(&t, h, &D_004D5838, 0, 15);
#else
                FUN_00156ab8(&t, &D_004D5838, 0, 15, h);
#endif
            }
            FUN_001a4640(lump_get_entry(D_003F8CA0, snd, 1), &mid, 1.0f);
            FUN_00220f00(self, &mid);
        }
    } else {
        VE *e = &self->vt[2];

        ((PFV)e->f)((char *)self + e->d);
    }
}
