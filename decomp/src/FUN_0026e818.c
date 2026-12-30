#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
} Obj;

typedef struct Self {
    char *vt;
    char pad4[0xEC];
    s32 ativo;   /* 0xF0 */
    s32 feito;   /* 0xF4 */
} Self;

typedef struct Parte {
    char *vt;
    char pad4[0xF0];
    f32 x;       /* 0xF4 */
    f32 y;       /* 0xF8 */
    char padFC[0x8C];
    f32 vel;     /* 0x188 */
} Parte;

extern struct { u32 seed; } D_003F7280;
extern f32 sqrtf(f32);
extern s32 FUN_0026f5c8(Self *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Parte *PhProp_construct_0029e3b0(void *, V3 *, s32, s32, f32, s32, u64, s32, s32);
#else
extern Parte *PhProp_construct_0029e3b0(void *, V3 *, s32, s32, s32, TargetMask, s32, f32, s32);
#endif
extern void FUN_00188d68(V3 *, Self *);
extern void FUN_0029e7b0(Parte *, s32);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define SELF(o, off) ((char *)(o) + VT(o, off)->d)
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)(SELF(_o, off)); })

static inline Obj *dono(Self *s) {
    return CALL0(Obj *, s, 0x138);
}

static inline f32 rnd(void) {
    D_003F7280.seed = D_003F7280.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7280.seed >> 16) * (1.0f / 65536);
}

static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

void FUN_0026e818(Self *self) {
    V3 dir;
    V3 pos;
    u64 mask;
    s32 i;
    s32 fp;

    if (self->ativo != 0 && self->feito == 0) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        i = 0;
        fp = FUN_0026f5c8(self);
        mask = CALL0(u64, dono(self), 0x30);
        while (mask != 0) {
            if ((s32)(mask & 1) != 0) {
                Parte *p;
                void *mem;
                s32 a;
                s32 b;
                s32 c;
                Obj *o;

                mem = FUN_0017b380(0x248);
                pos = *CALL0(V3 *, self, 0x8);
                a = CALL0(s32, self, 0x18);
                b = CALL0(s32, dono(self), 0x10);
                c = CALL0(s32, dono(self), 0x20);
#ifdef __mips__
                p = PhProp_construct_0029e3b0(mem, &pos, a, b, 1.0f, c, (u64)1 << i, 0x832E, 0);
#else
                p = PhProp_construct_0029e3b0(mem, &pos, a, b, c, (u64)1 << i, 0x832E, 1.0f, 0);
#endif
                p->vel = CALL0(f32, CALL0(Obj *, self, 0x150), 0x68);
                o = CALL0(Obj *, p, 0x138);
                {
                    VE *e = VT(o, 0x58);
                    char *th = (char *)o + e->d;
                    s32 v = CALL0(s32, dono(self), 0x50);
                    ((void (*)(void *, s32))e->fn)(th, v);
                }
                FUN_00188d68(&pos, self);
                dir = pos;
                vscale(&dir, 1.0f / sqrtf(vdot(&dir, &dir)));
                vscale(&dir, 2.0f);
                p->x = dir.x + (rnd() - 0.5f) * 313.0f * 0.5f;
                p->y = dir.y + (rnd() - 0.5f) * 313.0f * 0.5f;
                FUN_0029e7b0(p, 0x241);
            }
            mask >>= 1;
            i++;
        }
        {
            Obj *o = dono(self);
            ((void (*)(void *, s32))VT(o, 0x48)->fn)(SELF(o, 0x48), fp);
        }
        self->feito = 1;
    }
}
