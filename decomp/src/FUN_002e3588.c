/* FUN_002e3588: raio duplo de um chefe. Conta os quadros, move o alvo em passos de 30 quadros e, depois de 60,
 * traca dois raios ate o ponto, testa a colisao, sorteia os vertices do raio e solta faiscas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 delta; s16 pad; void *(*fn)(); } VEntry;
typedef struct { VEntry *vt; } Obj;
typedef struct { s32 id[2]; } Bones;
typedef union { Vec3 v; Bones b; } Slot; /* a vaga 0x50 tambem guarda os dois ossos */
typedef struct {
    VEntry *vt;
    u8 pad004[0x490 - 4];
    s32 timer;          /* 0x490 */
    u8 pad494[0x4A0 - 0x494];
    s32 f4A0;           /* 0x4A0 */
    void *f4A4;         /* 0x4A4 */
    u8 pad4A8[0x4B4 - 0x4A8];
    Vec3 from;          /* 0x4B4 */
    Vec3 to;            /* 0x4C0 */
    f32 len[2];         /* 0x4CC */
    s32 f4D4;
    s32 f4D8;
    s32 f4DC;
    s32 f4E0;
    s32 f4E4;
    Vec3 start[2][50];  /* 0x4E8 */
    Vec3 end[2][50];    /* 0x998 */
    s32 fE48[2][50];
    s32 fFD8[2][50];
    s32 f1168[2][50];
    s32 snd;            /* 0x12F8 */
} Beam;

/* Efeito com atraso. */
typedef struct Fx { void (*fn)(); s32 delay; f32 size; Vec3 pos; void *obj; } Fx; /* 0x1C */
typedef struct FxMgr { u8 p0[0x58]; s32 nFx; u8 p5C[8]; Fx *fx[100]; } FxMgr;

extern char D_003E8120[], D_003E8130[];
extern char D_006CC168[];
extern Vec3 D_004D5838;
extern Bones D_003F9B68[];
extern u32 D_003F7278;
extern s32 D_003F7368;
extern s32 D_003F736C;

extern s32 lib_fixunssfsi(f32);
extern float sqrtf(float);
extern s64 actor_get_flags(void *);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern void *FUN_002ca6c8(void *);
extern s32 FUN_002cb490(void *);
extern void FUN_002cb4d0(void *);
extern void FUN_002cb748(void *, Vec3 *);
extern void FUN_002e2a80(void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, Vec3 *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern f32 world_ground_height(s32, Vec3 *, f32);
extern f32 FUN_001bc918(s32, Vec3 *, Vec3 *, f32, void *, void **, s32, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, s32);
extern void particle_add(char *, Vec3 *, Vec3 *, f32);
extern void FUN_00259670(void *, s32, Vec3 *);
extern FxMgr *FUN_00296300(void);
extern void FUN_00297f10();
#ifdef __mips__ /* operator new: o gcc 2.95 marca o retorno como sem alias so pelo nome */
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif

/* Operadores de vetor do original (C++): o resultado vai para uma vaga de 16 bytes da pilha, dividida entre
   os trechos; por isso as Vec3 da funcao principal tem o nome do deslocamento (v30 = sp+0x30). */
static inline void V3Set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline Vec3 *V3Ctor(Vec3 *v, f32 x, f32 y, f32 z) { V3Set(v, x, y, z); return v; }
static inline void V3Sub(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void V3Add(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void V3Mul(Vec3 *r, Vec3 *a, f32 s) { V3Set(r, a->x * s, a->y * s, a->z * s); }
static inline void V3Scale(Vec3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline f32 V3Dot(Vec3 *a, Vec3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 InvSqrt(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void V3Cross(Vec3 *r, Vec3 *a, Vec3 *b) {
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

/* normaliza no lugar e devolve a copia em ret (o retorno descartado do original) */
static inline void V3Normalize(Vec3 *v, Vec3 *ret) { V3Scale(v, InvSqrt(V3Dot(v, v))); *ret = *v; }

/* lado = dir x (0,0,1), normalizado se nao for nulo */
static inline void V3Side(Vec3 *out, Vec3 *dir, Vec3 *up, Vec3 *side, Vec3 *r) {
    Vec3 *u = V3Ctor(up, 0.0f, 0.0f, 1.0f);

    V3Set(side, 0.0f, 0.0f, 0.0f);
    V3Set(r, 0.0f, 0.0f, 0.0f);
    V3Cross(r, dir, u);
    *side = *r;
    if (V3Dot(side, side) > 0.0f) V3Normalize(side, r);
    *out = *side;
}

static inline f32 Sqrt(f32 x) {
    return sqrtf(x);
}

#ifdef __mips__
static inline f32 Max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 Max(f32 a, f32 b) { f32 r; r = a < b ? b : a; return r; }
#endif

static inline Vec3 *GetPos(void *o) {
    VEntry *e = &((Obj *)o)->vt[1];
    return (Vec3 *)e->fn((char *)o + e->delta);
}

static inline f32 Rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * (1.0f / 65536.0f);
}

static inline Vec3 *RandDir(Vec3 *v) {
    V3Set(v, Rnd() * 2.0f - 1.0f, Rnd() * 2.0f - 1.0f, Rnd() * 2.0f - 1.0f);
    {
        Vec3 *w = v;
        V3Scale(w, InvSqrt(V3Dot(w, w)));
        return w;
    }
}

static inline s32 CanHit(void *o) {
    VEntry *e = &((Obj *)o)->vt[38];
    void *p = e->fn((char *)o + e->delta);
    VEntry *f = &((Obj *)p)->vt[4];

    return ((s32 (*)(void *))f->fn)((char *)p + f->delta);
}

/* cria um efeito em `src`; `tmp` e a copia do parametro por valor do C++ */
#define ADDFX(m, src, sz, del, tmp) { \
    void (*fn_)() = FUN_00297f10; \
    s32 i_; \
    for (i_ = 0; i_ < 100; i_++) { \
        if (!m->fx[i_]) { \
            Fx *t_ = __builtin_new(sizeof(Fx)); \
            tmp = src; \
            V3Set(&t_->pos, 0.0f, 0.0f, 0.0f); \
            t_->fn = fn_; \
            t_->delay = (f32)(del); \
            t_->size = sz; \
            t_->pos = tmp; \
            t_->obj = 0; \
            m->fx[i_] = t_; \
            if (fn_) t_->obj = 0; \
            m->nFx++; \
            break; \
        } \
    } }

void FUN_002e3588(Beam *self) {
    Vec3 pt, v20, v30, v40;
    Slot s50;
    Vec3 v60, v70, v80, v90, vA0, vB0, vC0, vD0, vE0, vF0, v100, v110, v120, v130, v140, v150;
    void *hit;
    s32 n = 30;
    s32 fade = 60;
    s32 phase = self->timer % n;

    if (self->timer < fade) {
        self->f4DC = 1;
        self->f4E0 = self->timer % 10 * 255 / 9;
    }
    self->f4D4 = 1;
    if (self->timer < fade) self->f4D8 = self->timer % 60 * 170 / 60; else self->f4D8 = 255;
    pt = self->to;
    if (self->timer >= 30) {
        f32 t;

        if (phase == 0) {
            f32 k = 24.0f;

            self->from = self->to;
            V3Sub(&v20, &self->from, GetPos(self));
            V3Normalize(&v20, &v30);
            {
                Vec3 *p = GetPos(FUN_002ca6c8(self));

                s50.v = v20;
                V3Mul(&v40, &s50.v, k);
                V3Add(&v30, p, &v40);
                self->to = v30;
            }
            v30 = self->to;
            self->to.z = world_ground_height(D_003F7368, &v30, 12.0f);
        }
        t = (f32)phase * (1.0f / (f32)n);
        v40 = self->from;
        V3Mul(&v30, &v40, 1.0f - t);
        v70 = self->to;
        V3Mul(&v60, &v70, t);
        V3Add(&v20, &v30, &v60);
        pt = v20;
        if (self->timer >= n * 2) {
            s32 i, done;

            if (self->timer == n * 2) {
                void *s = lump_get_entry(D_003E8120, D_003E8130, 1);

                v20 = *GetPos(self);
                self->snd = FUN_001a4640(s, &v20, 1.0f);
                FUN_001a36b8(self->snd);
            }
            self->f4E4 = 1;
            done = 0;
            V3Sub(&v20, &pt, GetPos(self));
            V3Normalize(&v20, &v30);
            V3Side(&v30, &v20, &v80, &v90, &vA0);
            V3Set(&v40, 0.0f, 0.0f, 0.0f);
            V3Set(&s50.v, v30.y * v20.z - v30.z * v20.y, v30.z * v20.x - v30.x * v20.z, v30.x * v20.y - v30.y * v20.x);
            v40 = s50.v;
            s50.b = D_003F9B68[0];
            for (i = 0; i < 2; i++) {
                s32 bone = s50.b.id[i];
                f32 *len = i == 0 ? &self->len[0] : &self->len[1];
                f32 side = i == 0 ? 1.0f : -1.0f;
                f32 dist, d, m;
                f32 back;
                s32 one, every;
                s32 j;

                V3Set(&v60, 0.0f, 0.0f, 0.0f);
                FUN_00259670(self, bone, &v60);
                V3Mul(&vB0, &v30, 6.0f);
                V3Mul(&v80, &vB0, side);
                V3Add(&v70, &pt, &v80);
                V3Sub(&v80, &v70, &v60);
                dist = Sqrt(V3Dot(&v80, &v80));
                V3Normalize(&v80, &v90);
                if (*len == -1.0f) *len = dist;
                v90 = v80;
                v90.z = 0.0f;
                back = 12.0f;
                V3Normalize(&v90, &vC0);
                V3Mul(&vC0, &v90, back);
                V3Sub(&vC0, &v60, &vC0);
                V3Sub(&vD0, &v70, &vC0);
                d = Sqrt(V3Dot(&vD0, &vD0));
                V3Normalize(&vD0, &vE0);
                one = 1;
                __asm__("" : "=r"(one) : "0"(one)); /* impede a propagacao da constante; nao gera codigo */
                m = Max(d - 24.0f, 36.0f);
                if (D_003F736C % (n >> 2) == 0 && !done) {
                    V3Mul(&vE0, &vD0, m);
                    hit = 0;
                    *len = FUN_001bc918(D_003F7368, &vC0, &vE0, 1.0f, self, &hit, 0, 0, 0, 0, one) * m;
                    if (hit) {
                        s32 ok = 0;

                        if (CanHit(hit) & 1) {
                            ok = one;
                            if (actor_get_flags(hit) & ((s64)1 << 36)) ok = 0;
                        }
                        if (ok) {
                            FUN_00163408(200.0f, 200.0f, hit, self, 0x40000000, 0, 0, 0, 0);
                        } else {
                            done = 1;
                            FUN_00163408(240.0f, 240.0f, hit, self, 0x40000000, 0, 0, 0, 0);
                        }
                        *len += 24.0f;
                    } else {
                        *len = dist;
                    }
                }
                V3Mul(&vF0, &vD0, *len);
                V3Add(&vE0, &vC0, &vF0);
                v70 = vE0;
                for (j = 0; j < 50; j++) {
                    f32 r = FUN_00188c88(self) * 2.0f;
                    f32 r2;

                    v120 = v40;
                    V3Mul(&v110, &v120, r - 1.0f);
                    V3Mul(&v100, &v110, 2.5f);
                    r2 = FUN_00188c88(self) * 2.0f;
                    v150 = v30;
                    V3Mul(&v140, &v150, r2 - 1.0f);
                    V3Mul(&v130, &v140, 2.5f);
                    V3Add(&vE0, &v100, &v130);
                    V3Add(&v100, &v60, &vE0);
                    *&self->start[i][j] = v100;
                    V3Add(&v100, &v70, &vE0);
                    *&self->end[i][j] = v100;
                    self->fE48[i][j] = FUN_00188c60(self) & 0xF;
                    self->fFD8[i][j] = FUN_00188c60(self) & 0xF;
                    self->f1168[i][j] = FUN_00188c60(self) % 100;
                }
                every = 16;
                if (D_003F736C % every) {
                    {
                        f32 size = 1.0f;
                        FxMgr *mgr = FUN_00296300();

                        vE0 = v70;
                        ADDFX(mgr, vE0, size, 0, v100)
                    }
                    for (j = 9; j >= 0; j--) {
                        vF0 = *RandDir(&v100);
                        vE0.z = 0.0f;
                        vE0.x = vF0.x * 4.0f + v70.x;
                        vE0.y = vF0.y * 4.0f + v70.y;
                        vE0.z += v70.z;
                        particle_add(D_006CC168, &vE0, &D_004D5838, 0.0f);
                    }
                }
            }
        }
    }
    FUN_002cb748(self, &pt);
    if (FUN_002cb490(self)) {
        FUN_001a4038(self->snd);
        self->snd = -1;
        FUN_002e2a80(self);
    } else if (self->f4A0 || self->f4A4 != FUN_002ca6c8(self)) {
        FUN_001a4038(self->snd);
        self->snd = -1;
        FUN_002cb4d0(self);
        FUN_002e2a80(self);
    }
}
