/* FUN_002e4890: emite 100 particulas num anel de raio crescente (D_003F9B70).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj {
    VEnt *vt;           /* 0x000 */
    char pad4[0x48C];
    s32 timer;          /* 0x490 */
} Obj;

asm(".extern D_003F9B70, 4");
extern f32 D_003F9B70;
extern struct { u32 seed; } D_003F7278;
extern char D_006CC1C0[];
extern char D_006CC218[];
extern V3 D_004D5838;

#ifdef __mips__
extern s32 actor_get_flags(Obj *);
#else
extern long long actor_get_flags(Obj *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(Obj *, s32);
#else
extern void FUN_00188fd0(Obj *, long long);
#endif
extern u32 FUN_00188c60(Obj *);
extern f32 FUN_00142c98(u16);
extern f32 FUN_00142d50(u16);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_002e4aa8(Obj *);

static inline s32 older(Obj *o, s32 t) {
    return o->timer > t;
}

static inline void set(V3 *d, f32 x, f32 y, f32 z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void add(V3 *d, V3 *a, V3 *b) {
    set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void scale(V3 *d, V3 *a, f32 k) {
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

void FUN_002e4890(Obj *self) {
    s32 i;
    s32 n;

    FUN_00188fd0(self, actor_get_flags(self) & ~0x200);
    if (older(self, 0xAF)) {
        n = (s32)(D_003F9B70 / 200.0f * 50.0f);
        for (i = 0; i < 100; i++) {
            u16 a = FUN_00188c60(self) % 0xFFFE;
            f32 c = FUN_00142c98(a);
            f32 s = FUN_00142d50(a);
            V3 v;
            V3 pos;
            V3 w;
            V3 *p;
            VEnt *e;
            u32 r;

            v.x = c;
            v.y = s;
            v.z = 0.0f;
            e = &self->vt[1];
            p = ((V3 * (*)(void *))e->fn)((char *)self + e->delta);
            scale(&w, &v, D_003F9B70);
            add(&pos, p, &w);
            particle_add(D_006CC1C0, &pos, &D_004D5838, 0.0f);
            r = rnd();
            scale(&w, &v, 20.0f);
            if ((s32)(r % 100) < n) {
                particle_add(D_006CC218, &pos, &w, 0.0f);
            }
        }
        D_003F9B70 += 4.0f;
        if (D_003F9B70 > 200.0f) {
            D_003F9B70 = 0.0f;
            FUN_002e4aa8(self);
        }
    }
}
