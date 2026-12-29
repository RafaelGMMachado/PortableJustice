/* FUN_00191298: sorteia posicao e direcao de uma particula a partir de um emissor (offsets, direcao base,
 * dois angulos, dispersao e variacao de velocidade). Nomes de campos sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Emit {
    s16 px, py, pz;     /* 0x00 deslocamento da posicao */
    s16 dx, dy, dz;     /* 0x06 direcao base */
    s16 rotZ, rotY;     /* 0x0C angulos da matriz da posicao */
    u16 sx, sy, sz;     /* 0x10 caixa de dispersao */
    s16 speed;          /* 0x16 variacao de velocidade */
    s16 spread;         /* 0x18 abertura do cone */
} Emit;

extern struct { u32 s; } D_003F7278;
extern float sqrtf(float);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern V3 *FUN_00142640(V3 *, Mat34 *, V3 *);

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, 0x30);
}

void FUN_00191298(Emit *e, V3 *pos, V3 *dir)
{
    V3 v;
    Mat34 m;
    V3 d;
    V3 n;
    V3 w;
    V3 u;
    Mat34 m2;
    f32 k;
    f32 r;

    v.x = (rndf() - 0.5f) * (f32) e->sx;
    v.y = (rndf() - 0.5f) * (f32) e->sy;
    v.z = (rndf() - 0.5f) * (f32) e->sz;
    mzero(&m);
    FUN_00140fb0(&m);
    FUN_00141bf0(&m, 2, e->rotZ);
    FUN_00141bf0(&m, 1, e->rotY);
    FUN_00142640(&v, &m, &v);
    v.x += (f32) e->px;
    v.y += (f32) e->py;
    v.z += (f32) e->pz;

    d.x = (f32) e->dx;
    d.y = (f32) e->dy;
    d.z = (f32) e->dz;
    n = d;
    k = 1.0f / sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
    n.x *= k;
    n.y *= k;
    n.z *= k;
    r = rndf() - 0.5f;
    u.x = n.x * r;
    u.y = n.y * r;
    u.z = n.z * r;
    w.x = u.x * (f32) e->speed;
    w.y = u.y * (f32) e->speed;
    w.z = u.z * (f32) e->speed;
    d.x += w.x;
    d.y += w.y;
    d.z += w.z;

    mzero(&m2);
    FUN_00140fb0(&m2);
    FUN_00141bf0(&m2, 2, rnd());
    FUN_00141bf0(&m2, 1, (s32) (rndf() * (f32) e->spread));
    FUN_00142640(&d, &m2, &d);
    FUN_00142640(&d, &m, &d);
    *pos = v;
    *dir = d;
}
