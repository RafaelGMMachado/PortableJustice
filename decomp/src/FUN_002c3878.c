/* FUN_002c3878 (idêntica byte a byte à FUN_002c2718): prepara e simula a malha solta (capa) presa ao ator: lê do modelo os pontos de colisão,
 * posiciona os quatro cantos pelos ossos e avança a simulação um quadro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { f32 m[12]; } Mat;

/* Cápsula de colisão da capa. */
typedef struct Caps {
    V3 a;               /* 0x00 */
    f32 ra;             /* 0x0C */
    V3 b;               /* 0x10 */
    f32 rb;             /* 0x1C */
    f32 f20, f24, f28;  /* 0x20 */
} Caps;

typedef struct CapsDef { s16 id, boneA, boneB, ra, rb, p20, p24, p28; } CapsDef;

typedef struct Model {
    char p0[0x48];
    u16 flags;          /* 0x48 */
    char p4A[0x14];
    u16 caps;           /* 0x5E */
} Model;

typedef struct Cloth {
    char p0[0x300];
    Mat world;          /* 0x300 */
    char p330[0xA0];
    char *vt;           /* 0x3D0 */
} Cloth;

typedef struct Actor {
    char *vt;
    char p4[0x484];
    Cloth *cloth;       /* 0x488 */
} Actor;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *);
typedef void (*PFStep)(void *, Mat *, f32, f32, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void *o_40(void *o) { VE *e = VENT(o, 0x40); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_58(void *o) { VE *e = VENT(o, 0x58); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_scale(void *o) { VE *e = VENT(o, 0x78); return ((PFF)e->f)((char *)o + e->d); }
static inline void *o_120(void *o) { VE *e = VENT(o, 0x120); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

extern void *lib_memset(void *, s32, u32);
extern void FUN_00143018(Mat *, V3 *, s32);
extern Caps *FUN_00112eb0(Cloth *, s32);
extern void FUN_00180f88(Model *, void *, V3 *, s32, s32, V3 *, s32, s32, f32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_0017e048(void *, BYREF(V3), s32, void *, f32, s32, Mat *);
extern void FUN_00142708(Mat *, Mat *);
extern void FUN_00142640(V3 *, Mat *, V3 *);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_00112d58(Cloth *, Mat *);
extern void FUN_00112e40(Cloth *, V3 *, V3 *, V3 *, V3 *);
extern s32 FUN_001481d0(void);
extern void FUN_00140fb0(Mat *);
extern void FUN_00259510(Actor *, Mat *);
extern void FUN_001430c8(Mat *, V3 *, s32, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }

void FUN_002c3878(Actor *self)
{
    V3 unused; /* 16 bytes sem uso no começo do quadro do original */
    V3 pos;
    Mat m;
    V3 c0;
    V3 tb;
    V3 c3;
    V3 c2;
    V3 c1;
    V3 zero;
    Mat root;
    Mat inv;
    Mat w;
    Mat winv;
    Model *mdl;
    void *pose;
    s32 yaw;

    if (!self->cloth)
        return;
    mdl = o_10(o_138(self));
    pose = o_58(o_40(o_120(self)));
    pos = *o_pos(self);
    yaw = o_yaw(self);
    mat_zero(&m);
    FUN_00143018(&m, &pos, yaw);
    if (mdl->flags & 0x100) {
        CapsDef *d = (CapsDef *)((char *)mdl + mdl->caps * 16);
        s32 i = 0;

        while (d->id >= 0) {
            Caps *k;

            v3_set(&c0, 0.0f, 0.0f, 0.0f);
            v3_set(&tb, 0.0f, 0.0f, 0.0f);
            k = FUN_00112eb0(self->cloth, i++);
            FUN_00180f88(mdl, pose, &pos, yaw, d->boneA, &c0, 0, 0, 1.0f);
            FUN_00180f88(mdl, pose, &pos, yaw, d->boneB, &tb, 0, 0, 1.0f);
            k->a = c0;
            k->b = tb;
            k->ra = d->ra;
            k->rb = d->rb;
            k->f20 = d->p20;
            k->f24 = d->p24;
            k->f28 = d->p28;
            d++;
        }
    }
    v3_set(&c0, 0.0f, 0.0f, 0.0f);
    v3_set(&c3, 0.0f, 0.0f, 0.0f);
    v3_set(&c2, 0.0f, 0.0f, 0.0f);
    v3_set(&c1, 0.0f, 0.0f, 0.0f);
    v3_set(&zero, 0.0f, 0.0f, 0.0f);
    mat_zero(&root);
    mat_zero(&inv);
    FUN_0017e2c0(mdl, BYREF_ARG(zero), 0, pose, 10, &c3, 0, 1.0f);
    FUN_0017e2c0(mdl, BYREF_ARG(zero), 0, pose, 11, &c2, 0, 1.0f);
    FUN_0017e2c0(mdl, BYREF_ARG(zero), 0, pose, 12, &c1, 0, 1.0f);
    FUN_0017e2c0(mdl, BYREF_ARG(zero), 0, pose, 13, &c0, 0, 1.0f);
    FUN_0017e048(mdl, BYREF_ARG(zero), 0, pose, 1.0f, 14, &root);
    FUN_00142708(&inv, &root);
    FUN_00142640(&c3, &inv, &c3);
    FUN_00142640(&c0, &inv, &c0);
    FUN_00142640(&c2, &inv, &c2);
    FUN_00142640(&c1, &inv, &c1);
    FUN_00141618(&root, &root, &m);
    c2.z += 1.05f;
    c1.z += 1.05f;
    c2.y -= 0.35f;
    c1.y -= 0.35f;
    c0.x += 0.45f;
    c0.z -= 0.2f;
    c0.y -= 0.25f;
    c3.x -= 0.45f;
    c3.y -= 0.15f;
    c3.z -= 0.15f;
    FUN_00112d58(self->cloth, &root);
    FUN_00112e40(self->cloth, &c0, &c1, &c2, &c3);
    if (!FUN_001481d0()) {
        mat_zero(&w);
        FUN_00140fb0(&w);
        if (self) {
            FUN_00259510(self, &w);
        } else {
            V3 *p = &pos;

            FUN_001430c8(&w, p, (s16)(yaw + 0x4000), o_scale(self));
        }
        mat_zero(&winv);
        FUN_00142708(&winv, &w);
        FUN_00141618(&winv, &self->cloth->world, &winv);
        {
            Cloth *c = self->cloth;
            VE *e = (VE *)(c->vt + 0x20);

            ((PFStep)e->f)((char *)c + e->d, &winv, 1.0f / 60.0f, 1.0f / 60.0f, 0.5f);
        }
    } else {
        Cloth *c = self->cloth;
        VE *e = (VE *)(c->vt + 0x18);

        ((PFV)e->f)((char *)c + e->d);
    }
}
