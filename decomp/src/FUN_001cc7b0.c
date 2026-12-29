/* FUN_001cc7b0: alcance de ataque (float) do personagem, conforme o estado e o tamanho da arma.
 * Nomes e tipos sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat33 { f32 m[3][3]; } Mat33;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Hero {
    VEnt *vt;
    char p04[0x368 - sizeof(VEnt *)];
    s32 id;                       /* 0x368 */
    char p36c[0x6B0 - 0x36C];
    V3 dir;                       /* 0x6B0 */
} Hero;

struct Tab { s32 kind; char p4[0xB4]; };   /* 0xB8 por jogador */

extern struct Tab D_006C2D60[];
extern void *Power_EffectShapeShift_type(void);
extern void *handle_target(void *);
extern s32 FUN_001ca4f0(void *);
#ifdef __mips__
extern void FUN_0017d850(void *, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#else
extern void FUN_0017d850(void *, long long, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#endif
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140f80(Mat33 *);
extern void FUN_001417d8(Mat33 *, s32, s16);
extern f32 *FUN_001424a8(V3 *, Mat33 *, V3 *);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return e->fn((char *)o + e->d);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->d);
}

static inline f32 vflt(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->d);
}

static inline void *weapon(Hero *self)
{
    return vptr(self, 37);
}

static inline Obj *part(Hero *self)
{
    void *w = weapon(self);
    void *h = vptr(w, 3);

    return (Obj *)handle_target(h);
}

static inline f32 fabs_s(f32 a)
{
    f32 r;

#ifdef __mips__
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
#else
    r = __builtin_fabsf(a);
#endif
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void mat_zero(Mat33 *m)
{
    lib_memset(m, 0, sizeof(Mat33));
}

f32 FUN_001cc7b0(Hero *self)
{
    if (D_006C2D60[self->id].kind == 1) {
        Obj *o = (Obj *)vptr(self, 42);
        VEnt *e = &o->vt[4];

        if (((s32 (*)(void *, void *))e->fn)((char *)o + e->d, Power_EffectShapeShift_type()) != 0)
            return vflt(self, 5) * 2.3f;
    }
    if (FUN_001ca4f0(self) == 4)
        return 70.0f;
    if (FUN_001ca4f0(self) == 1) {
        Obj *p = part(self);
        void *anim = vptr(vptr(p, 39), 2);
        V3 pos;
        Mat33 mat;
        Mat33 *m;
        V3 out;
        s32 x0, y0, z0, x1, y1, z1;

        if (anim == 0)
            return 9999.0f;
        FUN_0017d850(anim, -1, &x0, &y0, &z0, &x1, &y1, &z1);
        x1 -= x0;
        y1 -= y0;
        pos = self->dir;
        mat_zero(&mat);
        m = &mat;
        FUN_00140f80(m);
        FUN_001417d8(m, 2, -(vint(part(self), 3) + 0x4000));
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        FUN_001424a8(&out, m, &pos);
        if (fabs_s(out.y) > fabs_s(out.x))
            x1 = y1;
        return fmax_s((f32)x1, 70.0f);
    }
    return 48.0f;
}
