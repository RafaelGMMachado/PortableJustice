#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad0[0x14];
    V3 pos;             /* 0x14 */
    V3 end;             /* 0x20 */
    char pad2C[8];
    f32 floor;          /* 0x34 */
    char pad38[0xC];
    s32 solid;          /* 0x44 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_006CA7A8[];
extern V3 D_004D5838[];

extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void)
{
    return (f32)(s32)rnd16() * (1.0f / 65536.0f);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Fagulhas ao longo do segmento pos-end. Nomes são hipóteses. */
void FUN_002a2058(Self *self)
{
    V3 dir;
    V3 p;
    f32 step;
    s32 i, j, k;

    v3_sub(&dir, &self->pos, &self->end);
    step = (self->pos.z - self->floor) / 20.0f;
    if (self->solid) {
        for (i = 0; i < 20; i++) {
            V3 t;

            v3_scale(&t, &dir, frnd());
            v3_sub(&p, &self->pos, &t);
            particle_add(D_006CA7A8, &p, D_004D5838, 0.0f);
        }
    } else {
        for (j = 0; j < 20; j++) {
            for (k = 0; k < 1; k++) {
                if ((s32)(rnd16() % 100) < 66) {
                    V3 t;

                    v3_scale(&t, &dir, frnd());
                    v3_sub(&p, &self->pos, &t);
                    p.z = self->pos.z - step * (f32)j;
                    particle_add(D_006CA7A8, &p, D_004D5838, 0.0f);
                }
            }
        }
    }
}
