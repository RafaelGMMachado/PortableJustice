#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
#define POS(o) VC(V3 *, o, 0x8)

typedef struct Part { char p0[0xC]; char *vt; } Part;
typedef struct Hero {
    char *vt;
    char p4[0x728];
    Part *part[22];             /* 0x72C */
    s32 f784;
    s32 f788;
    s32 f78C;
} Hero;
typedef struct Player { char p0[0x6C]; Hero *obj; void *f70; char p74[0x44]; } Player;
typedef struct Boss {
    char *vt;
    char p4[0x504];
    s32 f508;
    s32 f50C, f510;
    s32 f514;                   /* contador */
    s32 f518, f51C, f520;
    s32 f524;                   /* quantidade de ondas */
    s32 f528;                   /* contador em que o ataque comeca */
} Boss;

asm(".extern D_003FBBB8, 4");
asm(".extern D_003F9AE4, 4");
asm(".extern D_003F9AE0, 4");
asm(".extern D_003F9AD8, 4");
asm(".extern D_003F9AD4, 4");
extern s32 D_003FBBB8;
extern struct { s32 v; } D_003F9AE4;
extern s32 D_003F9AE0;
extern char *D_003F9AD8;
extern char *D_003F9AD4;
extern V3 D_006CB880;
extern f32 D_006CB7F0[];
extern s32 D_006CB810[][2];
extern s32 D_006CB848[][2];
extern char D_003E72D0[];
extern char D_006CBC58[];
extern V3 D_004D5838;
extern Player D_006C2D60[];

extern void FUN_002cae10(void *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 FUN_002ca018(void *, u32);
extern s32 FUN_001ccca8(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00128150(void *, s32, V3 *, s32, s32, s32);
extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);
extern void FUN_002cdc00(void *, s32);
extern void FUN_002d0d88(void *, s32);

static inline void setMode(Hero *o, s32 mode)
{
    Part *c = o->part[o->f784];
    VE *e = (VE *)(c->vt + 0x28);

    if (((s32 (*)(void *, s32))e->f)((char *)c + e->d, mode) != 0)
        o->f78C = mode;
}

void FUN_002cee30(Boss *self)
{
    V3 a, b, c;
    s32 i, j, k, n, mark;
    s32 first;

    if (self->f514 == 1)
    {
        if (self->f508 == 1)
            self->f528 = 5;
        else
            self->f528 = 120;
    }
    if (self->f514 < self->f528)
        return;
    if (!D_003FBBB8) {
        D_006CB880.x = 0.0f;
        D_006CB880.y = 0.0f;
        D_006CB880.z = 0.0f;
        D_003FBBB8 = 1;
    }
    D_003F9AE4.v++;
    if (self->f514 == self->f528) {
        FUN_002cae10(self, D_003E72D0);
        D_003F9AE4.v = 0;
        D_003F9AE0 = -1;
        for (n = 0; n < 7; n++) {
            D_006CB7F0[n] = 0.0f;
            D_006CB810[n][0] = 0;
            D_006CB810[n][1] = 0;
            D_006CB848[n][0] = 0;
            D_006CB848[n][1] = 0;
        }
        return;
    }
    first = 15;
    if (self->f514 == self->f528 + 15) {
        FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AD4, 1), self, 1.0f);
        return;
    }
    asm("");
    if (D_003F9AE4.v == first)
        FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AD4, 1), self, 1.0f);
    mark = 40;
    if (D_003F9AE4.v == mark) {
        FUN_0017e2c0(VC(void *, VC(void *, self, 0x138), 0x10), ({ a = *POS(self); &a; }), VC(s32, self, 0x18),
                     VC(void *, VC(void *, VC(void *, self, 0x120), 0x40), 0x58), 0, &D_006CB880, 0,
                     VC(f32, self, 0x78));
        D_003F9AE0++;
    }
    for (i = 0; i <= D_003F9AE0; i++) {
        if (D_006CB7F0[i] < 500.0f) {
            D_006CB7F0[i] += 5.0f;
            for (j = 99; j >= 0; j--) {
                u16 ang = FUN_00188c60(self) % 0xFFFE;

                v3_set(&a, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
                v3_scale(&c, &a, D_006CB7F0[i]);
                v3_set(&b, D_006CB880.x + c.x, D_006CB880.y + c.y, D_006CB880.z + c.z + 15.0f);
                particle_add(D_006CBC58, &b, &D_004D5838, 0.0f);
            }
        }
        for (k = 0; k < 2; k++) {
            f32 d = FUN_002ca018(self, k);

            if (d < D_006CB7F0[i] + 60.0f && !D_006CB848[i][k] && FUN_001ccca8(k)
                && VC(s32, D_006C2D60[k].f70, 0x78)) {
                D_006CB848[i][k] = 1;
                VC1(void, D_006C2D60[k].f70, 0x48, s32, 0);
            }
            if (d < D_006CB7F0[i] && !D_006CB810[i][k]) {
                D_006CB810[i][k] = 1;
                if (POS(D_006C2D60[k].obj)->z < POS(self)->z + 10.0f
                    && !(actor_get_flags(D_006C2D60[k].obj) & 0x800000)) {
                    setMode(D_006C2D60[k].obj, 2);
                    FUN_00163408(90.0f, 100.0f, D_006C2D60[k].obj, self, 0, 0, 0, 0, 0);
                    {
                        V3 *p = POS(D_006C2D60[k].obj);
                        V3 *q = POS(self);

                        v3_set(&a, p->x - q->x, p->y - q->y, 0.0f);
                    }
                    {
                        V3 *w = &a;
                        v3_norm(w);
                        b = *w;
                    }
                    v3_mul(&a, 100.0f);
                    FUN_00128150(D_006C2D60[k].obj, 30, &a, 0, 0, 1);
                    FUN_0011dd38(D_006C2D60[k].obj, 0.0f, 60, 0, 255, 100, 120);
                }
            }
        }
        mark = 40;
        if (D_003F9AE4.v > mark) {
            if (D_006CB7F0[self->f524 - 1] >= 500.0f) {
                if (self->f508 == 1)
                    FUN_002cdc00(self, 0);
                else
                    FUN_002d0d88(self, 1);
            } else if (D_006CB7F0[D_003F9AE0] >= 500.0f) {
                FUN_002cae10(self, D_003E72D0);
                D_003F9AE4.v = 0;
            }
        }
    }
}
