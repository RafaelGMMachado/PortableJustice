#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { s32 a, b, c, d; } Str;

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
    char pad4[0x28];
    const char *nome;   /* 0x2C */
} Self;

typedef struct Parte {
    char *vt;
    char pad4[0xF0];
    f32 x;       /* 0xF4 */
    f32 y;       /* 0xF8 */
    char padFC[0x8C];
    f32 vel;     /* 0x188 */
} Parte;

extern Obj *D_003F7540;
extern const char D_003E3490[];
extern const char D_003E3538[];
extern f32 sqrtf(f32);
extern void gads_manager_create(void);
extern void string_key_make(Str *, const char *);
extern s32 FUN_0017da20(s32, s32);
extern s32 FUN_00188c60(Self *);
#ifdef __mips__
extern void FUN_0017e2c0(s32, V3 *, s32, s32, f32, s32, V3 *, s32);
#else
extern void FUN_0017e2c0(s32, V3 *, s32, s32, s32, V3 *, s32, f32);
#endif
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Parte *PhProp_construct_0029e2f0(void *, V3 *, s32, s32, f32, u64, s32, s32);
#else
extern Parte *PhProp_construct_0029e2f0(void *, V3 *, f32, s32, s32, TargetMask, s32, s32);
#endif
extern void FUN_00188d68(V3 *, Self *);
extern void FUN_0029e7b0(Parte *, s32);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define SELF(o, off) ((char *)(o) + VT(o, off)->d)
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)(SELF(_o, off)); })

static inline Obj *dono(Self *s) {
    return CALL0(Obj *, s, 0x138);
}

static inline Obj *mgr(void) {
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 existe(Self *self, Str *s) {
    Obj *m = mgr();
    VE *e = VT(m, 0x78);
    void *th = (char *)m + e->d;

    string_key_make(&s[0], D_003E3490);
    string_key_make(&s[1], self->nome);
    string_key_make(&s[2], D_003E3538);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(th, &s[0], &s[1], &s[2]);
}

static inline s32 conta(const char *nome, Str *s) {
    Obj *m = mgr();
    VE *e = VT(m, 0x58);
    void *th = (char *)m + e->d;

    string_key_make(&s[0], D_003E3490);
    string_key_make(&s[1], nome);
    string_key_make(&s[2], D_003E3538);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(th, &s[0], &s[1], &s[2]);
}

static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

void FUN_0026e2d8(Self *self) {
    s32 n = 0;
    union {
        Str s[6];
        struct {
            V3 dir __attribute__((aligned(16)));
            V3 alvo __attribute__((aligned(16)));
            V3 pos __attribute__((aligned(16)));
        } v;
    } u;

    if (existe(self, &u.s[0]))
        n = conta(self->nome, &u.s[3]);
    if (n != 0 && FUN_0017da20(CALL0(s32, dono(self), 0x10), 4) != 0) {
        s32 fp;
        s32 j;

        u.v.dir.x = 0.0f;
        u.v.dir.y = 0.0f;
        u.v.dir.z = 0.0f;
        u.v.alvo.x = 0.0f;
        u.v.alvo.y = 0.0f;
        u.v.alvo.z = 0.0f;
        fp = CALL0(s32, dono(self), 0x40);
        {
            Obj *o = dono(self);
            ((void (*)(void *, s32))VT(o, 0x48)->fn)(SELF(o, 0x48), 0x10);
        }
        for (j = 0; j < n; j++) {
            s32 i = 0;
            u64 mask = CALL0(u64, dono(self), 0x30);

            while (mask != 0) {
                if ((s32)(mask & 1) != 0) {
                    s32 t;
                    s32 a;
                    s32 b;
                    s32 c;
                    void *mem;
                    Parte *p;
                    Obj *o;

                    t = CALL0(s32, dono(self), 0x10);
                    u.v.pos = *CALL0(V3 *, self, 0x8);
                    a = CALL0(s32, self, 0x18);
                    b = (FUN_00188c60(self) & 3) + 0x1C;
#ifdef __mips__
                    FUN_0017e2c0(t, &u.v.pos, a, 0, CALL0(f32, self, 0x78), b, &u.v.alvo, 0);
#else
                    FUN_0017e2c0(t, &u.v.pos, a, 0, b, &u.v.alvo, 0, CALL0(f32, self, 0x78));
#endif
                    mem = FUN_0017b380(0x248);
                    b = CALL0(s32, dono(self), 0x10);
                    c = CALL0(s32, dono(self), 0x20);
#ifdef __mips__
                    p = PhProp_construct_0029e2f0(mem, &u.v.alvo, b, c, 1.0f, (u64)1 << i, 0x832E, 0);
#else
                    p = PhProp_construct_0029e2f0(mem, &u.v.alvo, 1.0f, b, c, (u64)1 << i, 0x832E, 0);
#endif
                    p->vel = CALL0(f32, CALL0(Obj *, self, 0x150), 0x68);
                    o = CALL0(Obj *, p, 0x138);
                    {
                        VE *e = VT(o, 0x58);
                        char *th = (char *)o + e->d;
                        s32 v = CALL0(s32, dono(self), 0x50);
                        ((void (*)(void *, s32))e->fn)(th, v);
                    }
                    FUN_00188d68(&u.v.pos, self);
                    u.v.dir = u.v.pos;
                    vscale(&u.v.dir, 1.0f / sqrtf(vdot(&u.v.dir, &u.v.dir)));
                    vscale(&u.v.dir, 10.0f);
                    p->x = u.v.dir.x;
                    p->y = u.v.dir.y;
                    FUN_0029e7b0(p, 0x600);
                }
                mask >>= 1;
                i++;
            }
        }
        {
            Obj *o = dono(self);
            ((void (*)(void *, s32))VT(o, 0x48)->fn)(SELF(o, 0x48), fp);
        }
    }
}
