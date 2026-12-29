#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat;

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
    char pad4[0x30];
    s32 cor;        /* 0x34 */
    char pad38[0x464];
    s32 ativo;      /* 0x49C */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern char D_00498810[];
extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(Self *, Mat *);
extern s32 FUN_00180d48(Obj *);
#ifdef __mips__
extern void FUN_00180e30(Obj *, s32);
#else
extern void FUN_00180e30(Obj *, long long);
#endif
extern s32 FUN_00180e10(Obj *, s32);
extern s32 FUN_00188c60(Self *);
extern void FUN_00180f88(Obj *, char *, V3 *, s32, s32, V3 *, s32 *, s32, f32);
#ifdef __mips__
extern void FUN_00181338(Obj *, Mat *, s32, V3 *, s32 *, f32);
#else
extern void FUN_00181338(Obj *, Mat *, s32, V3 *, f32, s32 *);
#endif
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern void face_sprite_add(V3 *, s32, s32, s32, s32, s32, s16, s32, f32, f32);
#else
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);
#endif

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline const s32 *menor(const s32 *a, const s32 *b) {
    return *b < *a ? b : a;
}

static inline s32 resto(s32 a, s32 b) {
    return a % b;
}

static inline Obj *malha(Self *self) {
    return CALL0(Obj *, CALL0(Obj *, self, 0x138), 0x10);
}

static inline void faisca(V3 *p, f32 base) {
    f32 f = FUN_00142d50(D_003F736C << 10) * 250.0f + base;

#ifdef __mips__
    face_sprite_add(p, 0xFA, 0, 0, 0x20, D_003FAC0C, (s16)(D_003F736C << 6), 7, 0.0f, f);
#else
    face_sprite_add(p, 0.0f, f, 0xFA, 0, 0, 0x20, D_003FAC0C, (s16)(D_003F736C << 6), 7);
#endif
}

void FUN_002de200(Self *self) {
    if (self->ativo != 0) {
        Mat m;
        s32 lim;
        s32 n[1];
        s32 i;
        s32 limite;
        s32 cor;
        s32 erros = 0;
        s32 u;

        lib_memset(&m, 0, 0x30);
        i = 0;
        FUN_00259510(self, &m);
        n[0] = FUN_00180d48(malha(self));
        FUN_00180e30(malha(self), CALL0(s32, CALL0(Obj *, self, 0x138), 0x30));
        cor = self->cor;
        lim = 50;
        limite = *menor(&lim, n);
        self->cor = 0xFF00FF;
        while (i < limite) {
            s32 k = resto(FUN_00188c60(self), n[0]);

            if (FUN_00180e10(malha(self), k)) {
                V3 p;
                char *t;

                p.x = 0.0f;
                erros = 0;
                p.y = 0.0f;
                p.z = 0.0f;
                t = CALL0(char *, CALL0(Obj *, CALL0(Obj *, self, 0x120), 0x40), 0x58);
                if (t != D_00498810) {
                    Obj *o = malha(self);
                    V3 q;
                    s32 ang;

                    q = *CALL0(V3 *, self, 0x8);
                    ang = CALL0(s32, self, 0x18);
                    FUN_00180f88(o, t, &q, ang, k, &p, &u, 0, CALL0(f32, self, 0x78));
                } else {
#ifdef __mips__
                    FUN_00181338(malha(self), &m, k, &p, &u, 1.0f);
#else
                    FUN_00181338(malha(self), &m, k, &p, 1.0f, &u);
#endif
                }
                i++;
                {
                    V3 *pp = &p;

                    faisca(pp, 20000.0f);
                }
            } else {
                if (++erros == 5) {
                    erros = 0;
                    i++;
                }
            }
        }
        self->cor = cor;
    }
}
