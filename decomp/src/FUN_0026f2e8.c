#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;

typedef struct Self {
    VEnt *vt;
    char pad4[0x54];
    u64 mask;
} Self;

typedef struct { s32 v[64]; } Table;

typedef void *(*GetFn)(void *);
typedef s32 (*GetIFn)(void *);
typedef u64 (*GetUFn)(void *);
typedef void (*SetFn)(void *, s32);

extern Table D_003E3548;
extern u32 D_003F7278;

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *part(Self *self)
{
    VEnt *e = VENT(self, 0x138);

    return (Base *)((GetFn)e->f)(SELFP(self, e));
}

static inline s32 get_anim(Base *o)
{
    VEnt *e = VENT(o, 0x40);
    return ((GetIFn)e->f)(SELFP(o, e));
}

static inline u64 get_mask(Base *o)
{
    VEnt *e = VENT(o, 0x30);
    return ((GetUFn)e->f)(SELFP(o, e));
}

static inline void set_anim(Base *o, s32 v)
{
    VEnt *e = VENT(o, 0x48);
    ((SetFn)e->f)(SELFP(o, e), v);
}

/* Sorteia entre lo e hi bits da mascara do objeto e os mantem ligados (nomes sao hipoteses). */
void FUN_0026f2e8(Self *self, s32 lo, s32 hi)
{
    Table t;
    u64 mask;
    u64 x;
    s32 old;
    s32 n;
    s32 i;
    s32 k;
    s32 r;

    if (lo == 0 && hi == 0)
        return;
    old = get_anim(part(self));
    set_anim(part(self), 8);
    self->mask = 0;
    mask = get_mask(part(self));
    n = 0;
    x = mask;
    t = D_003E3548;
    for (i = 0; x != 0; i++) {
        s32 bit = x & 1;

        x >>= 1;
        if (bit)
            t.v[n++] = i;
    }
    if (n == 0)
        return;
    if (lo < 0)
        lo = 0;
    if (lo > n)
        lo = n;
    if (hi > n)
        hi = n;
    if (lo == 0 && hi == 0)
        return;
    if (lo != hi) {
        D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
        r = n - (lo + (s32)(D_003F7278 >> 16) % (hi - lo));
    } else {
        r = lo;
    }
    k = r;
    if (k != 0) {
        u32 seed = D_003F7278;

        do {
            s32 j;
            s32 last;
            s32 pick;

            s32 m = n - 1;

            seed = seed * 0x19660D + 0x3C6EF35F;
            j = (s32)(seed >> 16) % m;
            n = m;
            last = t.v[n];
            pick = t.v[j];
            t.v[j] = last;
            mask &= ~((u64)1 << pick);
        } while (--k != 0);
        D_003F7278 = seed;
    }
    self->mask = mask;
    set_anim(part(self), old);
}
