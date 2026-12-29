#include "../include/function_names.h"
#include "../include/common.h"

/* Dano pela carga acumulada e pelo ângulo; grava o dano no alfa da cor. Nomes são hipóteses. */
typedef struct { s16 d; s16 i; void *f; } VEnt;

typedef struct {
    char *vt;
    char pad04[0x100];
    s32 charge;
} Self;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef u32 (*PFU)(void *);

extern s32 FUN_00181660(s32);
extern void *handle_target(void *);

static inline f32 fmxv(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm ("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}
static inline u32 *umax(u32 *a, u32 *b)
{
    return *a < *b ? b : a;
}
static inline f32 fabsv(f32 a)
{
    f32 r;
#ifdef __mips__
    asm ("abs.s %0,%1" : "=f"(r) : "f"(a));
#else
    r = __builtin_fabsf(a);
#endif
    return r;
}
static inline f32 ang(s16 d)
{
    return __builtin_abs(d) * (1.0f / 32768.0f);
}
static inline void setColor(Self *self, u32 c)
{
    char *o = (char *)VCALL(PFP, self, 0x138);
    VEnt *e = VENT(o, 0x58);
    ((void (*)(void *, u32))e->f)(o + e->d, c);
}

s32 FUN_0026ca18(Self *self)
{
    s32 dmg = 0;

    if (self->charge != 0) {
        s32 t = FUN_00181660(0);
        s32 h = VCALL(PFI, handle_target(VCALL(PFP, VCALL(PFP, self, 0x130), 0x30)), 0x18);
        s16 d = t - h - 0x4000;
        dmg = (s32)(self->charge / 60.0f * 180.0f - fmxv(64.0f, fabsv(ang(d)) * 127.0f));
        if (dmg > 0) {
            u32 color = VCALL(PFU, VCALL(PFP, self, 0x138), 0x50);
            u32 a, b, m, *p, al;

            a = dmg;
            b = color >> 24;
            p = umax(&a, &b);
            /* asm vazios: só acertam a ordem do and e do lw no cc1 do EE */
#ifdef __mips__
            asm("" : "=r"(m) : "0"(0xFFFFFF));
#else
            m = 0xFFFFFF;
#endif
            asm("" : "=r"(p) : "0"(p), "m"(b));
            m &= color;
            al = *p;
            asm("" : "=r"(al) : "0"(al), "r"(m));
            setColor(self, m | (al << 24));
        }
    }
    return dmg;
}
