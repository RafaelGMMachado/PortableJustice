/* FUN_0026aaf0: particulas girando em volta do objeto, com o emissor escolhido pelo
 * tipo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    VEnt *vt;
    char pad4[0xA4];
    s32 count;   /* 0xA8 */
    u32 type;    /* 0xAC */
    char padB0[4];
    s32 light;   /* 0xB4 */
    char padB8[0x2C];
    V3 last;     /* 0xE4 */
    u16 angle;   /* 0xF0 */
} Self;

extern s32 D_003F736C;
extern char D_006C7708[];
extern char D_006C7760[];
extern char D_006C77B8[];
extern char D_006C7810[];
extern char D_006C7868[];
extern char D_006C78C0[];

extern void ActionProp_v23(Self *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00188d68(V3 *, Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_00173298(void *);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vcalli(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *vpos(Self *o) {
    return (V3 *)vcall(o, 1);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *out, V3 *a, f32 k) {
    v3_set(out, a->x * k, a->y * k, a->z * k);
}

static inline s32 ang(s32 x) {
    return x * 0x3A;
}

void BoostProp_v23(Self *self) {
    V3 pos;
    V3 vel;
    s32 i;

    ActionProp_v23(self);
    {
        VEnt *e = &self->vt[4];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, (s16)(vcalli(self, 3) + 0x12C));
    }
    self->angle += 0x12C;
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&vel, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < self->count + 2; i++) {
        s32 a = D_003F736C + i * 0x2492;
        s16 b;
        V3 tmp;
        V3 dir;

        if (i != 0) {
            a = -a;
        }
        b = a * 0x5DC;
        pos = *vpos(self);
        if (i & 1) {
            pos.x += FUN_00142c98(b) * 8.0f;
            pos.y = vpos(self)->y + FUN_00142d50(ang(a * 10)) * 0.0f;
            pos.z += FUN_00142d50(b) * 8.0f;
        } else {
            pos.x += FUN_00142c98(b) * 8.0f;
            pos.y += FUN_00142d50(b) * 8.0f;
            pos.z = vpos(self)->z + FUN_00142d50(ang(a * 10)) * 0.0f;
        }
        FUN_00188d68(&dir, self);
        v3_mul(&tmp, &dir, 0.0f);
        vel = tmp;
        switch (self->type) {
        case 0:
            particle_add(D_006C77B8, &pos, &vel, 0.0f);
            break;
        case 1:
            particle_add(D_006C7810, &pos, &vel, 0.0f);
            break;
        case 2:
            particle_add(D_006C78C0, &pos, &vel, 0.0f);
            break;
        case 3:
            particle_add(D_006C7708, &pos, &vel, 0.0f);
            break;
        case 4:
            particle_add(D_006C7760, &pos, &vel, 0.0f);
            break;
        case 5:
            particle_add(D_006C7868, &pos, &vel, 0.0f);
            break;
        }
        if (i == 0) {
            self->last.x = pos.x;
            self->last.y = pos.y;
            self->last.z = vpos(self)->z + 16.0f;
            FUN_00173298(&self->light);
        }
    }
}
