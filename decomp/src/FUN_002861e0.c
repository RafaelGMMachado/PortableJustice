/* FUN_002861e0: passo de um projetil que voa rente ao chao: solta fagulhas em volta, acompanha a altura do terreno,
 * deixa rastro a cada tres quadros e empurra de lado o jogador que chegar perto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct H { void *p; } H;
typedef struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; } Trail;
typedef struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; Trail *slot[60]; } Mgr;
typedef struct Slot { Any *obj; Any *ctl; char p8[0xB0]; } Slot;
typedef struct Game { char p0[0x6C]; Slot s[2]; } Game;
typedef struct Self {
    char p0[0x18];
    char f18[0x30];
    V3 at;              /* 0x48 */
    s32 hit;            /* 0x54 */
} Self;

extern u32 D_003F7278;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern Game D_006C2D60;
extern char D_006C8A20[];
extern V3 D_004D5838;

/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern f32 sqrtf(f32);
extern void FUN_00173298(void *);
extern s64 actor_get_flags(void *);
extern void particle_add(char *, V3 *, V3 *, f32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern f32 FUN_001b5610(s32, V3 *, f32);
extern s32 FUN_001ccca8(s32);
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern Mgr *FUN_00296300(void);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline f32 v3_len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_normalize(V3 *v, V3 *ret) { v3_mul(v, rsqrt_(v3_len2(v))); *ret = *v; }
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_ball(V3 *v)
{
    v3_zero(v);
    do {
        v3_set(v, rnd1(), rnd1(), rnd1());
    } while (v3_len2(v) > 1.0f);
    return v;
}
static inline V3 *getpos(void *o)
{
    VE *e = &((Any *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline Any **player(s32 i)
{
    Game *g = &D_006C2D60;
    Slot *s = g->s;

    return &s[i].obj;
}
static inline s32 ctl_ready(Any *c)
{
    VE *e = &c->vt[15];

    return ((s32 (*)(void *))e->f)((char *)c + e->d);
}
static inline void ctl_push(Any *c, V3 *dir, f32 k)
{
    VE *e = &c->vt[13];

    ((void (*)(void *, V3 *, f32))e->f)((char *)c + e->d, dir, k);
}
static inline void trail_init(Trail *t)
{
    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h.p = 0;
    handle_set(&t->h, 0);
}
static inline void trail_add(Mgr *mgr, V3 *pa, V3 *pb, void *owner, s32 time)
{
    s32 k;

    for (k = 0; k < 60; k++) {
        if (!mgr->slot[k]) {
            Trail *t = __builtin_new(0x24);
            V3 a, b;

            trail_init(t);
            t->a = *pa;
            t->b = *pb;
            t->time = time;
            handle_set(&t->h, owner);
            {
                void *rf = t->h.p;

                a = *pa;
                b = *pb;
                if (rf) {
                    v3_addto(&a, getpos(handle_target(&t->h)));
                    v3_addto(&b, getpos(handle_target(&t->h)));
                }
            }
#ifdef __mips__
            t->fx = FUN_0018eb40(&a, &b, 20.0f, 150, 8, 0xC87864FF, 0.5f);
#else
            t->fx = FUN_0018eb40(&a, &b, 150, 8, 0xC87864FF, 20.0f, 0.5f);
#endif
            mgr->slot[k] = t;
            mgr->count++;
            break;
        }
    }
}
static inline void sparks(V3 *pos)
{
    V3 a, b, c, d;
    V3 pad[2];      /* o quadro reservado aqui e' reaproveitado por hits() */
    s32 n;

    for (n = 0; n < 10; n++) {
        c = *rand_ball(&d);
        v3_scale(&b, &c, 5.0f);
        v3_add(&a, pos, &b);
        particle_add(D_006C8A20, &a, &D_004D5838, 0.0f);
    }
}
static inline void ground(Self *self, V3 *pos)
{
    V3 a;

    a = *pos;
    {
        f32 h = FUN_001b5610(D_003F7368, &a, 72.0f);

        self->at = *pos;
        self->at.z = h + 15.0f;
    }
}
static inline void hits(Self *self, V3 *pos)
{
    V3 a, b, c, d, side, tmp;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i) && !(actor_get_flags(*player(i)) & 0x800000) && !self->hit) {
            v3_sub(&a, getpos(*player(i)), pos);
            if (sqrtf(a.x * a.x + a.y * a.y) < 60.0f && FUN_001ccca8(i) && ctl_ready(D_006C2D60.s[i].ctl)) {
                V3 *push;

                self->hit = 1;
                a = *getpos(*player(i));
                v3_sub(&b, pos, &a);
                v3_set(&c, 0.0f, 0.0f, 1.0f);
                v3_zero(&side);
                v3_cross(&tmp, &c, &b);
                side = tmp;
                v3_normalize(&side, &tmp);
                push = &side;
                if (rnd() % 10 < 5)
                    v3_neg(&side, &side);
                ctl_push(D_006C2D60.s[i].ctl, push, 0.4f);
            }
        }
    }
}

void BrainiacLightningBallEffect_v3(Self *self, V3 *pos)
{
    sparks(pos);
    ground(self, pos);
    FUN_00173298(self->f18);
    if (D_003F736C % 3 == 0)
        trail_add(FUN_00296300(), pos, pos, 0, 20);
    hits(self, pos);
}
