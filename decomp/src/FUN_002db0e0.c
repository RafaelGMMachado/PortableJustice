/* FUN_002db0e0: rastro em fita. Cria um segmento por vez (reto ou virada, atras do heroi mais proximo), testa a
 * colisao dos segmentos e desenha a fita. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { void *p[2]; } Pair;
typedef union { Vec3 v; Pair pair; } Slot; /* as vagas 0x30 e 0x40 tambem guardam o par de herois */
typedef struct { s16 delta; s16 pad; void *fn; } VEntry;
typedef struct { s32 on; Vec3 a; Vec3 b; } Seg;
typedef struct {
    u8 pad000[0x4A4];
    s32 mode;           /* 0x4A4 */
    u8 pad4A8[0x508 - 0x4A8];
    s32 f508;
    u8 pad50C[0x52C - 0x50C];
    f32 grow;           /* 0x52C */
    f32 age;            /* 0x530 */
    Seg seg[40];        /* 0x534 */
    s32 count;          /* 0x994 */
    s32 charge;         /* 0x998 */
    s32 last;           /* 0x99C */
} Trail;

struct Hero { u8 pad[0x6C]; void *obj; void *model; u8 pad74[0xB8 - 0x74]; };
extern struct Hero D_006C2D60[];
extern char D_003E7910[];
extern char D_003E7938[];
extern char D_006CBEF0[];
extern s32 D_003F7368;
extern f32 D_003FBC50;

extern s32 lib_fixunssfsi(f32);
extern f32 lib_sqrtf(f32);
extern s64 actor_get_flags(void *);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern s32 FUN_001ccca8(s32);
extern s32 FUN_002cb710(f32);
extern s32 FUN_002ca6c8(void *);
extern void FUN_002cb4d0(void *);
extern void FUN_002da5e8(void *);
extern void FUN_001a5a38(char *, char *, Vec3 *, f32);
extern void FUN_001bc918(s32, Vec3 *, Vec3 *, f32, void *, void **, s32, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, s32, s32, s32);
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void FUN_00259670(void *, s32, Vec3 *);
extern void FUN_002ddd70(void *, Vec3 *, Vec3 *);

/* Operadores de vetor do original (C++): o resultado vai para uma vaga de 16 bytes da pilha, dividida entre
   os trechos; por isso as Vec3 da funcao principal tem o nome do deslocamento (v30 = sp+0x30). */
static inline void V3Set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
/* construtor: devolve o proprio vetor, como no C++ (o produto vetorial rele o "up" por esse ponteiro) */
static inline Vec3 *V3Ctor(Vec3 *v, f32 x, f32 y, f32 z) { V3Set(v, x, y, z); return v; }
static inline void V3Sub(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void V3Add(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void V3Mul(Vec3 *r, Vec3 *a, f32 s) { V3Set(r, a->x * s, a->y * s, a->z * s); }
static inline void V3Neg(Vec3 *r, Vec3 *a) { V3Set(r, -a->x, -a->y, -a->z); }
static inline void V3AddTo(Vec3 *v, Vec3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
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
    f32 r;
#ifdef __mips__
    __asm__("sqrt.s %0,%1" : "=f"(r) : "f"(x));
#else
    r = __builtin_sqrtf(x);
#endif
    if (r != r) r = lib_sqrtf(x);
    return r;
}

#ifdef __mips__
static inline f32 Min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 Min(f32 a, f32 b) { f32 r; r = b < a ? b : a; return r; }
#endif
#ifdef __mips__
static inline f32 Max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 Max(f32 a, f32 b) { f32 r; r = a < b ? b : a; return r; }
#endif

void FUN_002db0e0(Trail *self) {
    Slot s30, s40;
    Vec3 v50, v60, v70, v80, v90, vA0, vB0, vC0, vD0, vE0, vF0;
    void *hit;
    Seg *cur = &self->seg[self->count - 1];

    if (cur->on) self->grow += 0.1f; else self->grow += 0.5f;
    {
        s32 lim = 0x28;
        s32 max = (self->mode ^ 1) ? lim : 0x12;

        if (self->grow >= 1.0f && self->count < max) {
            s32 turn;
            s32 i;

            self->grow -= 1.0f;
            s40.pair.p[0] = D_006C2D60[0].obj;
            s40.pair.p[1] = D_006C2D60[1].obj;
            s30.pair = s40.pair;
            V3Set(&v50, 0.0f, 0.0f, 0.0f);
            V3Set(&v60, 0.0f, 0.0f, 0.0f);

            if (cur->on) {
                v50 = cur->b;
                V3Sub(&v70, &cur->b, &cur->a);
                v60 = v70;
                v60.z = 0.0f;
                V3Normalize(&v60, &v70);
            } else {
                Seg *prev = &self->seg[self->count - 2];

                v50 = prev->b;
                V3Sub(&v70, &prev->b, &prev->a);
                v60 = v70;
                v60.z = 0.0f;
                V3Normalize(&v60, &v70);
                V3Side(&v70, &v60, &v80, &v90, &vA0);
                if (*(s32 *)&cur->a.x == 0) {
                    V3Neg(&v80, &v70);
                    v70 = v80;
                }
                V3Mul(&vA0, &v60, D_003FBC50);
                V3Mul(&v90, &vA0, 0.5f);
                V3Mul(&vC0, &v70, D_003FBC50);
                V3Mul(&vB0, &vC0, 0.5f);
                V3Add(&v80, &v90, &vB0);
                V3AddTo(&v50, &v80);
                v60 = v70;
            }

            V3Side(&v70, &v60, &v80, &v90, &vA0);

            {
                f32 best = 1e10f;
                void *found = 0;

                for (i = 0; i < 2; i++) {
                    void *who = s30.pair.p[i];

                    if (who && !(actor_get_flags(who) & 0x800000)) {
                        VEntry *vt = *(VEntry **)who;
                        f32 len;

                        V3Sub(&v80, ((Vec3 *(*)(void *))vt[1].fn)((u8 *)who + vt[1].delta), &v50);
                        len = v80.x * v80.x + v80.y * v80.y;
                        if (len < best) {
                            found = who;
                            best = len;
                        }
                    }
                }

                V3Set(&v80, 0.0f, 0.0f, 0.0f);
                if (found) {
                    VEntry *vt;

                    V3Set(&v90, 0.0f, 0.0f, 36.0f);
                    vt = *(VEntry **)found;
                    V3Add(&vA0, ((Vec3 *(*)(void *))vt[1].fn)((u8 *)found + vt[1].delta), &v90);
                    v80 = vA0;
                } else {
                    V3Mul(&vA0, &v60, 60.0f);
                    V3Add(&v90, &v50, &vA0);
                    v80 = v90;
                }
            }

            V3Sub(&v90, &v80, &v50);
            V3Normalize(&v90, &vA0);
            if (cur->on && self->count != max - 1) {
                if (V3Dot(&v90, &v60) > 0.707f) {
                    s32 roll = (u16)(FUN_00188c60(self) % 100U);

                    if (roll < 20) {
                        turn = 2;
                        if (self->mode != 1 || self->charge != -1) goto chosen;
                    }
                    turn = 0;
                    if (roll >= 40) goto chosen;
                    goto right;
                } else if (V3Dot(&v90, &v70) > 0.0f) {
                    if ((s32)(FUN_00188c60(self) % 100U) >= 40) {
right:
                    if (self->mode != 1 || self->charge != 1) turn = 1;
                    else turn = 0;
                    } else turn = 0;
                } else {
                    if ((s32)(FUN_00188c60(self) % 100U) >= 40) {
                    turn = 2;
                    if (self->mode == 1 && self->charge == -1) goto none;
                    } else turn = 0;
                }
            } else {
            none:
                turn = 0;
            }
        chosen:

            if (turn == 0) {
                f32 len = 24.0f;
                f32 dist = len + FUN_00188c88(self) * 48.0f;

                V3Mul(&vB0, &v60, dist);
                V3Add(&vA0, &v50, &vB0);
                vA0.z = v80.z;
                self->seg[self->count].on = 1;
                (&self->seg[self->count])->a = v50; /* o endereco tomado antes do campo muda a ordem do bloco */
                self->seg[self->count].b = vA0;
            } else if (turn == 1) {
                self->seg[self->count].on = 0;
                *(s32 *)&self->seg[self->count].a.x = turn;
                self->charge++;
            } else {
                self->seg[self->count].on = 0;
                *(s32 *)&self->seg[self->count].a.x = 0;
                self->charge--;
            }

            if ((u32)(turn - 1) < 2) {
                FUN_001a5a38(D_003E7910, D_003E7938, &v50, 1.0f);
            }
            self->count++;
        }
    }

    if (self->grow >= 1.0f) {
        self->grow = 1.0f;
        self->age += 0.033333335f;
    }

    if (FUN_002cb710(0.1f)) {
        s32 i;

        for (i = 0; i < self->count; i++) {
            if (self->seg[i].on) {
                Seg *s = &self->seg[i];
                Vec3 *a = &s->a;
                Vec3 *b = &s->b;
                s32 k;

                s30.v.x = b->x - a->x; s30.v.y = b->y - a->y; s30.v.z = b->z - a->z;
                s40.v = s30.v;
                s40.v.z = 0.0f;
                V3Normalize(&s30.v, &v50);
                V3Scale(&s30.v, Sqrt(V3Dot(&s40.v, &s40.v)));
                if (i == self->count - 1) {
                    V3Scale(&s30.v, self->grow);
                }
                hit = 0;
                v50 = *a;
                FUN_001bc918(D_003F7368, &v50, &s30.v, 1.0f, self, &hit, 0, 0, 0, 0, 1);
                if (hit && (actor_get_flags(hit) & ((s64)8 << 32))) {
                    FUN_00163408(120.0f, 120.0f, hit, self, 0, 0, 0, 0, 0);
                    for (k = 0; k < 2; k++) {
                        void *hero = D_006C2D60[k].obj;

                        if (hero && hit == hero && FUN_001ccca8(k)) {
                            void *obj;
                            VEntry *vt;

                            V3Normalize(&s40.v, &v50);
                            V3Set(&v50, 0.0f, 0.0f, 1.0f);
                            V3Set(&v60, 0.0f, 0.0f, 0.0f);
                            obj = D_006C2D60[k].model;
                            V3Set(&v70, 0.0f, 0.0f, 0.0f);
                            V3Cross(&v70, &s40.v, &v50);
                            v60 = v70;
                            vt = *(VEntry **)obj;
                            ((void (*)(void *, Vec3 *, f32))vt[13].fn)((u8 *)obj + vt[13].delta, &v60, 0.4f);
                        }
                    }
                }
            }
        }
    }

    {
        Vec3 *last = 0;
        s32 i;

        FUN_0018b530(D_006CBEF0, 0xFF, 0x32, (s32)((1.0f - self->age) * 5.0f), 0x14, 0xFF, 0x32,
                     (s32)((1.0f - self->age) * 5.0f) - 0x64, 12.0f, 12.0f, 0.0f, 0x14, 0, 1, 6, 0);

        for (i = 0; i < self->count; i++) {
            f32 fade = 1.0f;

            if (i == self->count - 1) fade = self->grow;

            if (self->seg[i].on) {
                Vec3 *a = &self->seg[i].a;

                V3Sub(&v50, (a + 1), a);
                V3Mul(&s40.v, &v50, fade);
                s30.v.x = s40.v.x + a->x; s30.v.y = s40.v.y + a->y; s30.v.z = s40.v.z + a->z;
                V3Sub(&s40.v, (a + 1), a);
                V3Normalize(&s40.v, &v50);
                V3Side(&v50, &s40.v, &v60, &v70, &v80);
                V3Mul(&v60, &v50, D_003FBC50);
                V3Scale(&v60, 0.5f);
                V3Neg(&v70, &v60);
                V3Add(&v80, a, &v60);
                V3Add(&v90, a, &v70);
                if (i == 0) {
                    FUN_00259670(self, 0x13, &v80);
                    FUN_00259670(self, 9, &v90);
                }
                V3Add(&vD0, &s30.v, &v60);
                FUN_002ddd70(self, &v80, &vD0);
                V3Add(&vD0, &s30.v, &v70);
                FUN_002ddd70(self, &v90, &vD0);
                last = a; /* so aqui: "a" fica com uma atribuicao, e o cc1 nao rele a origem a cada store */
            } else if (last) {
                f32 grow2;
                f32 sign;
                f32 bend;
                f32 rest;
                s32 *flag = (s32 *)&self->seg[i].a;

                { f32 dx = last[1].x - last->x, dy = last[1].y - last->y; s30.v.x = dx; s30.v.y = dy; s30.v.z = 0.0f; }
                V3Normalize(&s30.v, &s40.v);
                V3Side(&s40.v, &s30.v, &v50, &v60, &v70);
                V3Mul(&v50, &s40.v, D_003FBC50);
                V3Scale(&v50, 0.5f);
                grow2 = fade + fade;
                bend = Min(1.0f, grow2);
                V3Neg(&v60, &v50);
                rest = Max(0.0f, grow2 - 1.0f);
                sign = 1.0f;
                if (*flag) sign = -1.0f;
                V3Mul(&v80, &v50, sign);
                V3Add(&v70, last + 1, &v80);
                V3Mul(&v90, &s30.v, D_003FBC50);
                V3Add(&v80, &v70, &v90);
                V3Mul(&vE0, &v60, 2.0f);
                V3Mul(&vA0, &vE0, sign);
                V3Add(&v90, &v80, &vA0);
                V3Sub(&vF0, &v80, &v70);
                V3Mul(&vB0, &vF0, bend);
                V3Add(&vA0, &v70, &vB0);
                FUN_002ddd70(self, &v70, &vA0);
                if (rest > 0.0f) {
                    V3Sub(&vC0, &v90, &v80);
                    V3Mul(&vB0, &vC0, rest);
                    V3Add(&vA0, &v80, &vB0);
                    FUN_002ddd70(self, &v80, &vA0);
                }
            }
        }
    }

    if (self->last != FUN_002ca6c8(self) || self->f508 != 0) {
        FUN_002cb4d0(self);
        FUN_002da5e8(self);
    } else if (self->age >= 1.0f) {
        FUN_002da5e8(self);
    }
}
