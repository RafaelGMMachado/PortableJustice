#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
extern s32 lib_fixunssfsi(f32);
#define POS(o) VC(V3 *, o, 0x8)

typedef struct H { void *p; } H;
typedef struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; } Trail;
typedef struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; Trail *slot[60]; } Mgr;
typedef struct Boss {
    char *vt;
    char p4[0x500];
    s32 f504;
    s32 f508;
    s32 f50C;
    s32 f510;
    s32 f514;
    s32 f518;
    char p51C[0x38];
    s32 f554;
    char p558[0x10];
    V3 f568;
    char p574[0x2D8];
    s32 f84C;
} Boss;

extern struct { s32 v; } D_003FABCC;
extern s32 D_003FAC0C;
extern char D_003E71D0[];
extern char D_006CBC00[], D_006CBAF8[];
extern s32 D_006CBD60[];
extern void FUN_002cce00(void *);
extern void FUN_002cae10(void *, char *);
extern void FUN_002caaf0(void *, s32);
extern void FUN_002cdab8(void *);
extern void FUN_002cd8a0(void *);
extern void FUN_002cd958(void *);
extern void FUN_002cda10(void *);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern V3 FUN_00188d68(void *);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern void boss_SparkPlug_type(void);
extern void GameObject_type(void);
extern void *lib_dynamic_cast(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern void FUN_002d40c0(void *);
extern void FUN_002d7528(void *);

/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern s64 actor_get_flags(void *);
extern Mgr *FUN_00296300(void);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void trail_init(Trail *t)
{
    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h.p = 0;
    handle_set(&t->h, 0);
}
static inline void trail_add(Mgr *mgr, V3 *pa, V3 *pb, void *owner, s32 time, V3 *ta, V3 *tb)
{
    s32 k;

    for (k = 0; k < 60; k++) {
        if (!mgr->slot[k]) {
            Trail *t = __builtin_new(0x24);

            trail_init(t);
            t->a = *pa;
            t->b = *pb;
            t->time = time;
            handle_set(&t->h, owner);
            {
                void *rf = t->h.p;

                *ta = *pa;
                *tb = *pb;
                if (rf) {
                    v3_addto(ta, POS(handle_target(&t->h)));
                    v3_addto(tb, POS(handle_target(&t->h)));
                }
            }
#ifdef __mips__
            t->fx = FUN_0018eb40(ta, tb, 20.0f, 100, 8, 0xC87864FF, 0.5f);
#else
            t->fx = FUN_0018eb40(ta, tb, 100, 8, 0xC87864FF, 20.0f, 0.5f);
#endif
            mgr->slot[k] = t;
            mgr->count++;
            break;
        }
    }
}

/* dynamic_cast do g++ (FUN_00346850); as funcoes sao os typeinfo */
static inline void *dcast(void *o)
{
    VE *e;

    if (!o)
        return 0;
    e = *(VE **)o;
    return lib_dynamic_cast(e->f, boss_SparkPlug_type, 1, (char *)o + e->d, GameObject_type, o);
}

void boss_Brainiac_v23(Boss *self)
{
    V3 a;
    s32 p0;
    V3 b;
    s32 p1;
    V3 c;
    s32 p2;
    V3 d;
    s32 p3;
    V3 e;
    s32 p4;
    V3 g;
    s32 p5;
    void *list[128];

    FUN_002cce00(self);
    self->f514++;
    self->f518++;
    if (D_003FABCC.v <= 0) {
        if (self->f504) {
            FUN_002cae10(self, D_003E71D0);
            FUN_002caaf0(self, -1);
            self->f508 = self->f504;
            self->f504 = 0;
            self->f514 = 0;
        }
        return;
    }
    switch (self->f50C) {
    case 0:
        FUN_002cdab8(self);
        break;
    case 1:
        FUN_002cd8a0(self);
        break;
    case 2:
        FUN_002cd958(self);
        break;
    case 3:
        FUN_002cda10(self);
        break;
    }
    if (self->f554 && !(actor_get_flags(self) & 0x800000)) {
        s32 k;

        if (FUN_00188c60(self) % 100 < 20) {
            s32 time;
            s32 i, m;

            b = FUN_00188d68(self);
            v3_scale(&a, &b, 15.0f);
            a.z = FUN_00188c88(self) * 10.0f + 60.0f;
            c = FUN_00188d68(self);
            v3_set(&b, c.x * 30.0f, c.y * 30.0f, 0.0f);
            time = FUN_00188c60(self) % 35 + 15;
            {
                Mgr *mgr = FUN_00296300();
                V3 *pa = &a;

                trail_add(mgr, &b, pa, self, time, &d, &e);
            }
            if (FUN_00188c60(self) % 100 < 40) {
                v3_add(&c, POS(self), &a);
                for (m = 4; m >= 0; m--) {
                    g = FUN_00188d68(self);
                    v3_scale(&d, &g, 10.0f);
                    particle_add(D_006CBC00, &c, &d, 0.0f);
                }
            }
            {
                V3 *p = POS(self);

                v3_set(&c, p->x + b.x, p->y + b.y, 0.0f);
            }
            for (i = 9; i >= 0; i--) {
                e = FUN_00188d68(self);
                v3_set(&d, e.x * 15.0f, e.y * 15.0f, e.z * 15.0f + 15.0f);
                particle_add(D_006CBAF8, &c, &d, 0.0f);
                particle_add(D_006CBC00, &c, &d, 0.0f);
            }
        }
        {
            V3 *p = POS(self);

            c = FUN_00188d68(self);
            v3_scale(&b, &c, 2.5f);
            v3_set(&a, p->x + b.x, p->y + b.y, p->z + b.z + 40.0f);
        }
        for (k = 1; k >= 0; k--) {
            face_sprite_add(&a, 5.0f, 15000.0f, 100, 100, 200, 72, D_003FAC0C, 0, 2);
            a.z -= 30.0f;
        }
    }
    if (!self->f84C) {
        s32 n, k;

        v3_set(&b, 10000.0f, 10000.0f, 10000.0f);
        v3_sub(&a, &self->f568, &b);
        v3_set(&c, 10000.0f, 10000.0f, 10000.0f);
        v3_add(&b, &self->f568, &c);
        FUN_00182890(&a, &b, list, 128);
        n = 0;
        for (k = 0; list[k] && !self->f84C; k++) {
            void *o = dcast(list[k]);

            if (o && !D_006CBD60[n]) {
                FUN_002d40c0(o);
                n++;
                FUN_002d7528(o);
                if (n == 4)
                    self->f84C = 1;
            }
        }
    }
}
