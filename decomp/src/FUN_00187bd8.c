#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
struct VE { s16 d; s16 i; void *f; };
typedef void (*PFSF)(void *, f32);
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL1E(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); char *t_ = o_ + e_->d; ((T)e_->f)(t_, x); })

struct Box {
    char *vt;       /* 0x00 */
    char p4[4];
    f32 f8;         /* 0x08 */
    f32 fC;         /* 0x0C */
    u8 b10;         /* 0x10 */
    u8 b11;         /* 0x11 */
    char p12[6];
    V2 half;        /* 0x18 */
};

extern float sqrtf(float);
#ifdef __mips__
extern void FUN_0017d850(void *, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#else
extern void FUN_0017d850(void *, long long, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#endif

static inline f32 fmxv(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

void FUN_00187bd8(struct Box *self, void *src)
{
    union { V3 a; V2 z; } u;
    V3 b;

    if (src) {
        s32 x0, y0, z0, x1, y1, z1;
        f32 dx, dy;

        FUN_0017d850(src, -1, &x0, &y0, &z0, &x1, &y1, &z1);
        v3set(&u.a, x0, y0, z0);
        v3set(&b, x1, y1, z1);
        dx = u.a.x - b.x;
        dy = u.a.y - b.y;
        VCALL1E(PFSF, self, 0x30, sqrtf(dx * dx + dy * dy) * 0.5f);
        self->fC = b.z - u.a.z;
        self->b10 = (s32)fmxv(self->f8, self->fC);
        self->b11 = (s32)self->fC + 1;
        v2set(&self->half, (b.x - u.a.x) * 0.5f, (b.y - u.a.y) * 0.5f);
    } else {
        VCALL1E(PFSF, self, 0x30, 0.0f);
        v2set(&u.z, 0.0f, 0.0f);
        self->b10 = 1;
        self->half = u.z;
        self->fC = 0.0f;
        self->b11 = 1;
    }
}
