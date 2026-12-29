/* FUN_001c8d90: prepara e simula a malha solta (capa) de um modelo, com pose, posicao e angulo dados pelo
 * chamador; irma da FUN_002c2718 e da FUN_002c3878. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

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
    char p0[0x64];
    f32 f64;            /* 0x64 */
    char p68[0x42C];
    f32 f494;           /* 0x494 */
} Actor;

typedef void (*PFV)(void *);
typedef void (*PFStep)(void *, Mat *, f32, f32, f32);

extern void *lib_memset(void *, s32, u32);
extern void FUN_00143018(Mat *, V3 *, s32);
extern Caps *FUN_00112eb0(Cloth *, s32);
#ifdef __mips__
extern void FUN_00180f88(Model *, void *, V3 *, s32, s32, V3 *, s32, s32, f32);
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_0017e048(void *, V3, s32, void *, s32, Mat *, f32);
#else
/* As definições recebem vetores por valor ou por ponteiro ao contrário destas; no console a chamada é a mesma. */
extern void FUN_00180f88(Model *, void *, V3 *, s16, s32, V3 *, f32 *, Mat *, f32);
extern void FUN_0017e2c0(void *, V3 *, s16, void *, s32, V3 *, V3 *, f32);
#define FUN_0017e2c0(a, v, ...) FUN_0017e2c0(a, &(v), __VA_ARGS__)
extern void FUN_0017e048(void *, V3 *, s16, void *, f32, s32, Mat *);
#define FUN_0017e048(self, v, angle, h, idx, out, scale) FUN_0017e048(self, &(v), angle, h, scale, idx, out)
#endif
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

void FUN_001c8d90(Cloth *cloth, Model *mdl, void *pose, Actor *actor, V3 *pos, s16 yaw, s32 useInv, f32 scale)
{
    V3 unused; /* 16 bytes sem uso no começo do quadro do original */
    Mat m;
    V3 c0;
    V3 c3;
    V3 p;
    V3 c2;
    V3 c1;
    V3 zero;
    Mat root;
    Mat inv;
    Mat w;
    V3 q;
    Mat winv;

    if (!cloth)
        return;
    mat_zero(&m);
    c0 = *pos;
    FUN_00143018(&m, &c0, yaw);
    if (mdl->flags & 0x100) {
        CapsDef *d = (CapsDef *)((char *)mdl + mdl->caps * 16);
        s32 i = 0;

        while (d->id >= 0) {
            Caps *k;

            v3_set(&c0, 0.0f, 0.0f, 0.0f);
            v3_set(&c3, 0.0f, 0.0f, 0.0f);
            k = FUN_00112eb0(cloth, i++);
            p = *pos;
            FUN_00180f88(mdl, pose, &p, yaw, d->boneA, &c0, 0, 0, 1.0f);
            p = *pos;
            FUN_00180f88(mdl, pose, &p, yaw, d->boneB, &c3, 0, 0, 1.0f);
            k->a = c0;
            k->b = c3;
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
    FUN_0017e2c0(mdl, zero, 0, pose, 10, &c3, 0, 1.0f);
    FUN_0017e2c0(mdl, zero, 0, pose, 11, &c2, 0, 1.0f);
    FUN_0017e2c0(mdl, zero, 0, pose, 12, &c1, 0, 1.0f);
    FUN_0017e2c0(mdl, zero, 0, pose, 13, &c0, 0, 1.0f);
    FUN_0017e048(mdl, zero, 0, pose, 14, &root, 1.0f);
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
    c3.z -= 0.15f;
    c3.y -= 0.15f;
    FUN_00112d58(cloth, &root);
    FUN_00112e40(cloth, &c0, &c1, &c2, &c3);
    if (actor)
        actor->f494 = actor->f64;
    if (!FUN_001481d0()) {
        mat_zero(&w);
        FUN_00140fb0(&w);
        if (actor) {
            FUN_00259510(actor, &w);
        } else {
            q = *pos;
            FUN_001430c8(&w, &q, (s16)(yaw + 0x4000), scale);
        }
        {
            VE *e;

            mat_zero(&winv);
            FUN_00142708(&winv, &w);
            FUN_00141618(&winv, &cloth->world, &winv);
            e = (VE *)(cloth->vt + 0x20);
            ((PFStep)e->f)((char *)cloth + e->d, useInv ? &winv : 0, EE_CONST(1.0f / 60.0f), EE_CONST(1.0f / 60.0f), 0.5f);
        }
    } else {
        VE *e = (VE *)(cloth->vt + 0x18);

        ((PFV)e->f)((char *)cloth + e->d);
    }
}
