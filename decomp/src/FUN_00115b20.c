#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Mtx { f32 m[3][4]; };
typedef struct { f32 m[4][4]; } Proj;

extern f32 D_003F8594;
extern float sqrtf(float);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140ff0(void *cam);
extern void FUN_00140fb0(struct Mtx *);
extern void FUN_00142168(struct Mtx *, f32 x, f32 y, f32 z);
extern void FUN_00142038(Proj *p, f32 a, f32 aspecto, f32 campo, f32 b, f32 longe, f32 perto, f32 c);
extern void FUN_00141430(void *cam, struct Mtx *vista, Proj *p);

static inline void clear_mtx(struct Mtx *p)
{
    lib_memset(p, 0, sizeof(*p));
}

static inline void clear_proj(Proj *p)
{
    lib_memset(p, 0, sizeof(*p));
}

static inline void set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 cross(const V3 *a, const V3 *b)
{
    V3 r;

    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

static inline void normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* Monta a camera: matriz de vista olhando em "dir" a partir de "pos" e a
 * matriz de projecao, e entrega as duas ao objeto. */
void FUN_00115b20(void *cam, const V3 *pos, const V3 *dir)
{
    Proj proj;
    struct Mtx m;
    V3 axis;
    V3 right;
    V3 up;
    V3 fwd;
    f32 campo;

    lib_memset(&proj, 0, sizeof(proj));
    clear_mtx(&m);
    FUN_00140ff0(cam);
    set(&axis, 0.0f, 0.0f, 1.0f);
    set(&right, 0.0f, 0.0f, 0.0f);
    set(&up, 0.0f, 0.0f, 0.0f);
    set(&fwd, dir->x, dir->y, dir->z);
    campo = D_003F8594;
    right = cross(&fwd, &axis);
    normalize(&right);
    up = cross(&fwd, &right);
    normalize(&up);
    FUN_00140fb0(&m);
    m.m[0][0] = right.x;
    m.m[0][3] = right.y;
    m.m[1][2] = right.z;
    m.m[0][1] = up.x;
    m.m[1][0] = up.y;
    m.m[1][3] = up.z;
    m.m[0][2] = fwd.x;
    m.m[1][1] = fwd.y;
    m.m[2][0] = fwd.z;
    FUN_00142168(&m, -pos->x, -pos->y, -pos->z);
    FUN_00142038(&proj, 1.0f, 0.46666667f, campo, 1.0f, 4095.9375f, 18.0f, 1800.0f);
    FUN_00141430(cam, &m, &proj);
}
