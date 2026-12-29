/* FUN_001f8510: a cada quadro, em cada ponto do emissor (no máximo 5), orienta o efeito, solta uma fagulha e, em quadros
 * alternados, acrescenta um trecho de rastro atravessado. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct Emit { s32 on; s32 id; } Emit;
typedef struct H { void *p; } H;
typedef struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; } Trail;
typedef struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; Trail *slot[60]; } Mgr;
typedef struct Item { Emit emit; Mat m; } Item;
/* emissor (o mesmo objeto da FUN_001f7a00) */
typedef struct Emitter {
    s32 count;          /* 0x00 */
    char p4[0x18];
    Item items[5];      /* 0x1C */
} Emitter;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_006C4548[];

/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void FUN_00143180(Mat *, V3 *, V3 *, f32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat *);
extern s32 FUN_0018af88(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern Mgr *FUN_00296300(void);
extern s32 lib_fixunssfsi(f32);
extern V3 *FUN_001f8be0(V3 *out, Emitter *self, s32 i);
extern V3 *FUN_001f7f20(V3 *out, Emitter *self, s32 i);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline f32 v3_len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_dir(V3 *v)
{
    V3 *w = v;

    v3_set(v, rnd1(), rnd1(), rnd1());
    v3_mul(w, rsqrt_(v3_len2(v)));
    return w;
}
static inline void look(Mat *m, V3 *a, V3 *b, V3 *p, V3 *t, f32 k) { *a = *p; *b = *t; FUN_00143180(m, a, b, k); }
static inline void start(Item *it)
{
    if (!FUN_0018af88(it->emit.id)) {
        it->emit.id = FUN_0018ac88();
        it->emit.on = 1;
    }
    FUN_0018ad50(it->emit.id);
    FUN_0018adc8(it->emit.id, &it->m);
}
static inline const s32 *imin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline void vs(V3 *r, V3 *a, V3 *p, f32 k) { *a = *p; v3_scale(r, a, k); }
static inline V3 *getpos(void *o)
{
    VE *e = &((Any *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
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
            t->fx = FUN_0018eb40(&a, &b, 10.0f, 40, 8, 0xC87864FF, 0.5f);
#else
            t->fx = FUN_0018eb40(&a, &b, 40, 8, 0xC87864FF, 10.0f, 0.5f);
#endif
            mgr->slot[k] = t;
            mgr->count++;
            break;
        }
    }
}

void FUN_001f8510(Emitter *self)
{
    V3 p, d, b, pa, pb, c, t, a, r, y;
    s32 i;
    s32 n;

    { s32 max = 5; n = *imin(&self->count, &max); }
    for (i = 0; i < n; i++) {
        FUN_001f8be0(&p, self, i);
        FUN_001f7f20(&d, self, i);
        v3_set(&b, d.y, -d.x, 0.0f);
        vs(&pb, &c, &b, 3.0f);
        v3_add(&pa, &p, &pb);
        vs(&t, &a, &b, 3.0f);
        v3_sub(&pb, &p, &t);
        v3_set(&t, 0.0f, 1.0f, 0.0f);
        look(&self->items[i].m, &r, &y, &p, &t, 1.0f);
        start(&self->items[i]);
        a = *rand_dir(&r);
        v3_scale(&t, &a, 2.0f);
        v3_zero(&a);
        do {
            v3_set(&a, rnd1(), rnd1(), rnd1());
        } while (v3_len2(&a) > 1.0f);
        v3_mul(&a, 10.6f);
        a.z += 1.633f;
        particle_add(D_006C4548, &t, &a, 0.0f);
        if (D_003F736C & 1)
            trail_add(FUN_00296300(), &pa, &pb, 0, 6);
        FUN_0018ad88(self->items[i].emit.id);
    }
}
