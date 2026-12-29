/* FUN_002e98f0: ataque de um chefe: cria quatro objetos em pontos fixos, solta particulas em anel, liga os
 * objetos e faz o efeito final. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *(*f)(); } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Node { struct Node *next; char p4[8]; void *obj; } Node;

typedef struct {
    char pad00[0x40];
    u64 lo : 50;
    u64 type : 6;
} Actor;

typedef struct { V3 a; char p0c[0x34 - 12]; } Pt;

typedef struct {
    VE *vt;
    s16 angle;                  /* 0x004 */
    char pad006[0x20 - 6];
    char f20[0x48C - 0x20];
    char pad48C[0x494 - 0x48C];
    s32 f494;
    s32 f498;
    s32 f49C;
    char pad4A0[0x4AC - 0x4A0];
    s32 f4AC;
    s32 f4B0;
    char pad4B4[4];
    s32 f4B8;
    s32 f4BC;
    char pad4C0[0x4EC - 0x4C0];
    f32 f4EC;
    f32 f4F0;
    char pad4F4[0x50C - 0x4F4];
    Node *list;                 /* 0x50C */
} Self;

extern s32 D_003FBCD8;
extern u32 D_003F7278;
extern V3 D_004D5838;
extern V3 D_006CC2C8[4];
extern char D_006CC2F8[], D_006CC350[], D_006CC3A8[], D_006CC400[], D_006CC4B0[];
extern char D_003E8200[], D_003E83E0[], D_003E84F0[], D_003E8500[], D_003E8510[], D_003E8528[], D_003E8538[];

extern f32 FUN_00188c88(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern V3 FUN_00182c38(V3 *, s32, s32, s8 *, s32);
extern void *FUN_001846f0(char *, V3 *, s16, s32);
extern void FUN_00139e98(f32, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
/* com retorno s32 o `sd` do tipo vai para o delay slot do jal */
extern s32 FUN_00174bc8(void *, void *, void *);
extern void FUN_002cae10(void *, char *);
extern void FUN_00181ce8(void *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_002ca790(void *, int, int);
extern s32 FUN_002cb710(f32);
extern void FUN_00135ee8(void *, s32);
extern void FUN_001a4038(s32);
extern void list_free_all(void *);
extern void FUN_002cc230(void *, int);
extern void FUN_00259790(void *, u32, V3 *, V3 *);

static inline V3 *v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; return v; }
static inline V3 *v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); return r; }
static inline V3 *v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); return r; }
static inline V3 *v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); return r; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_acc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 inv_sqrt(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline void v3_normalize(V3 *v, V3 *ret) { v3_scale(v, inv_sqrt(v3_dot(v, v))); *ret = *v; }

static inline V3 *get_pos(void *o) {
    VE *e = &((Obj *)o)->vt[1];
    return (V3 *)e->f((char *)o + e->d);
}

static inline s32 rnd_n(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline void *obj_part(void *o) {
    VE *e = &((Obj *)o)->vt[39];
    return e->f((char *)o + e->d);
}

static inline void *obj_model(void *o) {
    VE *e = &((Obj *)o)->vt[41];
    return e->f((char *)o + e->d);
}

static inline f32 model_radius(void *m) {
    VE *e = &((Obj *)m)->vt[9];
    return ((f32 (*)(void *))e->f)((char *)m + e->d);
}

/* cor remontada por componentes, como o construtor Cor(r, g, b, a) do C++ (CODEGEN_MAP C299) */
static inline u32 cor_pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 cor_alfa(u32 c, u32 a) { return cor_pack(c, c >> 8, c >> 16, a); }

void FUN_002e98f0(Self *self)
{
    V3 v00;
    V3 v10;
    V3 v20;
    V3 v30;
    V3 v40;
    V3 v50;
    s8 flag[16];
    V3 v70;
    u32 i;
    s32 all;
    Node *n;

    i = 0;
    if (self->f498 == 0 && self->f4BC == D_003FBCD8) {
        for (; i < 4; i++) {
            void *o;
            V3 *d;

            v3_set(&v00, FUN_00188c88(self), FUN_00188c88(self), 0.0f);
            v3_set(&v10, FUN_00142c98(self->angle), FUN_00142d50(self->angle), 0.0f);
            if (v3_dot(&v00, &v10) < 0.0f)
                v3_set(&v00, -v00.x, -v00.y, -v00.z);
            v10 = v00;
            v3_normalize(&v10, &v20);
            v3_scale(&v10, 86.0f);
            v3_set(&v40, FUN_00142c98(self->angle), FUN_00142d50(self->angle), 0.0f);
            d = &D_006CC2C8[i];
            v3_add(&v30, &v40, &v10);
            v3_mul(&v50, &v00, 100.0f);
            v3_add(&v20, &v30, &v50);
            v3_add(&v30, get_pos(self), &v20);
            *d = v30;
            flag[0] = 0;
            v40 = *d;
            v30 = FUN_00182c38(&v40, 0x56, 0x18, flag, 0);
            if (!flag[0])
                v30 = *d;
            *d = v30;
            o = FUN_001846f0(D_003E84F0, &v30, 0, 0);
            {
                void *p = obj_part(o);
                VE *e = &((Obj *)p)->vt[10];
                u32 color = ((u32 (*)(void *))e->f)((char *)p + e->d);
                void *q = obj_part(o);
                VE *f = &((Obj *)q)->vt[11];

                ((void (*)(void *, u32))f->f)((char *)q + f->d, cor_alfa(color, 0xFF));
            }
            {
                void *m = obj_model(o);
                VE *h = &((Obj *)m)->vt[10];

                ((void (*)(void *, f32))h->f)((char *)m + h->d, model_radius(obj_model(o)) * 0.35f);
            }
            FUN_00139e98(0.01f, o);
            FUN_00188fd0(o, actor_get_flags(o) | 0x80000000000LL);
            ((Actor *)o)->type = 0x10;
            FUN_00174bc8(&self->list, self->f20, o);
            FUN_002cae10(o, D_003E8500);
            FUN_00181ce8(o);
        }
        self->f498 = 1;
    }

    if (self->f4BC >= D_003FBCD8) {
        if (self->f4BC == D_003FBCD8) {
            s32 j;

            for (j = 0; j < 4; j++) {
                void *s = lump_get_entry(D_003E8200, D_003E8510, 1);

                v00 = D_006CC2C8[j];
                FUN_001a4640(s, &v00, 1.0f);
            }
        }
        for (i = 0; i < 0xFFFE; i += 0x5DC) {
            v3_set(&v00, FUN_00142c98(i), FUN_00142d50(i), 0.0f);
            v3_set(&v10, 0.0f, 0.0f, 0.0f);
            if (!(D_003FBCD8 + 0x1E < self->f4BC)) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    v3_mul(&v30, &v00, 24.0f);
                    v3_add(&v20, &D_006CC2C8[k], &v30);
                    v10 = v20;
                    v3_mul(&v30, &v00, FUN_00188c88(self) * 24.0f);
                    v3_add(&v20, &D_006CC2C8[k], &v30);
                    if (rnd_n(100) < 30)
                        particle_add(D_006CC350, &v10, &D_004D5838, 0.0f);
                    if (rnd_n(100) < 30)
                        particle_add(D_006CC400, &v10, &v00, 0.0f);
                    if (rnd_n(100) == 0)
                        particle_add(D_006CC3A8, &v20, &D_004D5838, 0.0f);
                }
            }
        }
    }

    if (self->f4BC == D_003FBCD8 + 0x28) {
        for (n = self->list; n; n = n->next) {
            void *o = n->obj;

            FUN_002cae10(o, D_003E8528);
            FUN_002ca790(o, 3, 0);
        }
    }

    if (D_003FBCD8 + 0x1E < self->f4BC) {
        if (FUN_002cb710(1.0f)) {
            
                all = 1;
            for (n = self->list; n; n = n->next) {
                void *o = n->obj;

                if (!(actor_get_flags(o) & 0x800000))
                    all = 0;
                else if (!(actor_get_flags(o) & 0x200000))
                    FUN_00135ee8(o, 0);
            }
            if (all) {
                void *s;

                FUN_001a4038(self->f4B8);
                self->f4B8 = -1;
                s = lump_get_entry(D_003E8200, D_003E8538, 1);
                v00 = *get_pos(self);
                FUN_001a4640(s, &v00, 1.0f);
                list_free_all(&self->list);
                self->f4B0 = self->f4AC;
                self->f4BC = 0;
                self->f4AC = 3;
                FUN_002cae10(self, D_003E83E0);
                self->f498 = 0;
                self->f49C = 0;
                self->f494 = 0;
                {
                    VE *e = &self->vt[6];
                    ((void (*)(void *, f32))e->f)((char *)self + e->d, self->f4EC);
                }
                {
                    VE *e = &self->vt[8];
                    ((void (*)(void *, f32))e->f)((char *)self + e->d, self->f4F0);
                }
                FUN_002cc230(self, 0);
            }
        }
    }

    for (i = 0; i < 8; i++) {
        s32 j;

        V3 *p;

        p = get_pos(self);
        v3_mul(&v10, &((Pt *)((char *)self + 0x520))[i].a, 86.0f);
        v3_add(&v00, p, &v10);
        p = get_pos(self);
        v3_mul(&v20, &((Pt *)((char *)self + 0x52C))[i].a, 86.0f);
        v3_add(&v10, p, &v20);
        v3_sub(&v20, &v10, &v00);
        for (j = 0; j < 10; j++) {
            V3 v80;

            f32 r = FUN_00188c88(self);

            v80 = v20;
            v3_mul(&v70, &v80, r);
            v3_add(&v30, &v00, &v70);
            v30.z += FUN_00188c88(self) * 150.0f;
            particle_add(D_006CC4B0, &v30, &D_004D5838, 0.0f);
        }
    }

    FUN_00259790(self, 0, v3_set(&v70, 0.0f, 0.0f, 0.0f), v3_set(&v00, 0.0f, 0.0f, 0.0f));
    v3_mul(&v10, &v00, 4.0f);
    v3_acc(&v70, &v10);
    particle_add(D_006CC2F8, &v70, &D_004D5838, 0.0f);
    {
        VE *e = &self->vt[35];
        void *o = e->f((char *)self + e->d);
        VE *f = &((Obj *)o)->vt[6];

        ((void (*)(void *, void *, V3 *))f->f)((char *)o + f->d, self, v3_set(&v10, 0.0f, 0.0f, 0.0f));
    }
}
