/* FUN_00259900: ataque em arco: busca os objetos numa caixa em volta do ator, filtra pela
 * faixa de altura e pelo arco a frente e aplica o dano. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;

typedef void *(*GetFn)(void *);
typedef V3 *(*GetPosFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef s32 (*IntFn)(void *);

extern void FUN_00181bb8(u64 *);
extern void FUN_00182890(V3 *, V3 *, Base **, s32);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern s32 FUN_00259378(void *, V3, s16, s16, f32, f32);
#else
extern s32 FUN_00259378(void *, BYREF(V3), s16, s16, f32, f32);
#endif
extern u64 actor_get_flags(void *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off) {
    VEnt *e = VENT(o, off);

    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

static inline f32 vfloat(Base *o, s32 off) {
    VEnt *e = VENT(o, off);

    return ((FloatFn)e->f)(SELFP(o, e));
}

static inline s32 vint(Base *o, s32 off) {
    VEnt *e = VENT(o, off);

    return ((IntFn)e->f)(SELFP(o, e));
}

static inline V3 *vpos(Base *o) {
    VEnt *e = VENT(o, 0x8);

    return ((GetPosFn)e->f)(SELFP(o, e));
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k) {
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline s32 breakable(Base *t) {
    s32 e = 0;

    if (vint(vget(t, 0x130), 0x20) & 1) {
        e = 1;
        if (actor_get_flags(t) & (0x8000ULL << 21)) {
            e = 0;
        }
    }
    return e;
}

void FUN_00259900(Base *self, u32 flags, f32 damage, f32 len, f32 arc, f32 height, f32 size) {
    V3 pos;
    V3 min;
    V3 max;
    V3 ext;
    V3 half;
    V3 ext2;
    Base *list[64];
    u64 mask;
    s16 cone;
    f32 top;
    f32 z, bottom;
    s32 i;

    pos = *vpos(self);
    cone = (s16)(arc * 65535.0f / 360.0f * 0.5f);
    z = pos.z + height;
    size *= 0.5f;
    bottom = z - size;
    top = z + size;
    mask = 0x820300;
    v3_set(&ext, len, len, len);
    v3_set(&ext2, len, len, len);
    v3_mul(&half, &ext, 1.5f);
    v3_sub(&min, &pos, &half);
    v3_add(&max, &pos, &half);
    FUN_00181bb8(&mask);
    FUN_00182890(&min, &max, list, 64);
    FUN_00181bd0();
    for (i = 0; list[i] != 0; i++) {
        Base *t = list[i];
        f32 tz = vpos(t)->z;
        f32 tt = tz + vfloat(t, 0x38);

        if (tz < top && bottom < tt) {
            f32 r = vfloat(self, 0x28);

#ifdef __mips__
            if (FUN_00259378(t, pos, vint(self, 0x18), cone, 0.0f, r + len)) {
#else
            if (FUN_00259378(t, BYREF_ARG(pos), vint(self, 0x18), cone, 0.0f, r + len)) {
#endif
                if (breakable(t)) {
#ifdef __mips__
                    FUN_00163408(t, self, 200.0f, 200.0f, flags, 0, 0, 0, 0);
#else
                    FUN_00163408(200.0f, 200.0f, t, self, flags, 0, 0, 0, 0);
#endif
                } else if (actor_get_flags(t) & ~actor_get_flags(self) & (0xC000ULL << 21)) {
#ifdef __mips__
                    FUN_00163408(t, self, damage, damage, flags, 0, 0, 0, 0);
#else
                    FUN_00163408(damage, damage, t, self, flags, 0, 0, 0, 0);
#endif
                }
            }
        }
    }
}
