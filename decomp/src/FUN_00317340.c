/* FUN_00317340: solta particulas em `count` pontos ao longo da lateral do objeto,
 * a partir da frente/direita dele, subindo com velocidade aleatoria (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char *vt;
    char pad4[0x140];
    s32 count;
} Obj;

extern char D_006CE7F0[];
extern char D_006CE848[];

extern void FUN_00259670(Obj *, s32, V3 *);
extern u32 lib_fixunssfsi(f32);
extern f32 FUN_00188c88(Obj *);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

static inline V3 v3_normalize(V3 *v)
{
    v3_scale(v, v, inv_sqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

void FUN_00317340(Obj *self)
{
    V3 side, front, pos;
    V3 t0, t1, t2, t3, t4, t5; /* temporarios: a ordem e o reuso definem os slots da pilha */
    s32 i;

    v3_set(&side, 0.0f, 0.0f, 0.0f);
    v3_set(&front, 0.0f, 0.0f, 0.0f);
    FUN_00259670(self, 0, &side);
    FUN_00259670(self, 8, &front);
    side.z = vpos(self)->z;
    v3_sub(&pos, &side, vpos(self));
    side = pos;
    pos = v3_normalize(&side);
    v3_set(&side, -side.x, -side.y, -side.z);
    front.z = vpos(self)->z;
    v3_sub(&pos, &front, vpos(self));
    front = pos;
    pos = v3_normalize(&front);
    {
        V3 *p = vpos(self);

        t2 = front;
        v3_scale(&t1, &t2, 24.0f);
        v3_add(&t0, p, &t1);
        t4 = side;
        v3_scale(&t3, &t4, 24.0f);
        v3_set(&pos, t0.x + t3.x, t0.y + t3.y, t0.z + t3.z + 36.0f);
    }
    for (i = 0; i < self->count; i++) {
        f32 k = FUN_00188c88(self) * 20.0f;

        v3_scale(&t0, &side, k);
        t1 = t0;
        t1.z = 36.0f;
        particle_add(D_006CE7F0, &pos, &t0, 0.0f);
        particle_add(D_006CE848, &pos, &t1, 0.0f);
        t5 = front;
        v3_scale(&t2, &t5, 0.7f);
        v3_sub(&pos, &pos, &t2);
    }
}
