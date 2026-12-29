/* FUN_002ad3f0: desenho de um objeto (hipótese): cor, luz do chão e o modelo.
 * Chamadas virtuais do g++ 2.95: entrada da vtable = { s16 delta; s16 index; fn }. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; char p4[0xC]; u8 b10; } Obj;

extern u32 D_003F7278;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern char D_00498810[];
extern V3 D_004D5B18;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180e30(void *, s32);
extern s32 FUN_00180e10(void *, s32);
extern void FUN_00180f88(void *, void *, V3, s32, s32, V3 *, f32 *, void *, f32);
extern void FUN_00181338(void *, Mat34 *, s32, V3 *, f32 *, f32);
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern Obj *handle_target(void *);
extern s32 FUN_001804c8(void *, s32, f32, f32, Mat34 *, s32, void *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00172608(C4 *);
extern f32 visibility_at(s32, V3 *);
extern void FUN_00172050(f32);
extern void FUN_0017e9c8(s32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern s32 FUN_0017ea50(void);
extern void FUN_00172898(void);
extern void FUN_002576d8(Obj *, s32, s32, s32, s32);
extern void FUN_00257858(Obj *, s32, s32, s32, s32);
extern void FUN_00172888(void);

/* chamada virtual: T = tipo devolvido, n = índice na vtable. O acesso é *(VE **)_o, não _o->vt: como campo
 * de struct, o gcc supõe que não há alias com `n` (pilha) e adianta a leitura. */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *v, const V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

/* abs.s: no original um dos dois sai de asm inline e o outro de fabsf (o escalonamento só casa assim) */
static inline f32 fabs_(f32 x)
{
    f32 r;
#ifdef __mips__
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
#else
    r = __builtin_fabsf(x);
#endif
    return r;
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, sizeof(Mat34));
}

void QueenBeeFloor_v24(Obj *self)
{
    V3 pos;
    Mat34 mtx;
    u32 col;

    {
        Obj *r = VC(Obj *, self, 40);

        ((void (*)(void *, void *))(*(VE **)r)[4].fn)((char *)r + (*(VE **)r)[4].delta, self);
    }
    VC(void, VC(Obj *, self, 42), 7);
    pos = *VC(V3 *, self, 1);
    pos.z += VC(f32, self, 7) * 0.5f;
    mzero(&mtx);
    FUN_00259510(self, &mtx);
    col = VC(u32, VC(Obj *, self, 39), 10);
    {
        C4 off;
        C4 t;

        c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
        off = t;
        if (actor_get_flags(self) & 0x400000) {
            c4_set(&off, 0xFF, 0xFF, 0xFF, 0);
            FUN_00188fd0(self, actor_get_flags(self) & ~0x400000);
        } else if (VC(s32, VC(Obj *, self, 39), 14) & 4) {
            c4_set(&off, 0xC8, 0xC8, 0xC8, 0);
        }
        FUN_00172608(&off);
        {
            V3 p = *VC(V3 *, self, 1);
            V3 nrm;
            V3 d;
            V3 base;
            f32 g = VC(f32, VC(Obj *, self, 39), 16);
            f32 half = VC(f32, self, 7) * 0.5f;
            f32 k;

            k = -(__builtin_fabsf(p.z - g + half) / fabs_(D_004D5B18.z));
            nrm = D_004D5B18;
            v3_set(&d, k * nrm.x, k * nrm.y, 0.0f);
            v3_set(&base, p.x, p.y, VC(f32, VC(Obj *, self, 39), 16));
            v3_add(&d, &base);
            FUN_00172050(visibility_at(D_003F7368, &d));
            FUN_00172888();
        }
        FUN_0017e9c8((s32)((f32)((col >> 24) & 0xFF) / 255.0f * 128.0f));
        {
            void *anim = VC(void *, VC(Obj *, self, 39), 2);
            void *tex = VC(void *, VC(Obj *, self, 39), 4);
            void *skin = VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11);

            gs_send_registers(anim, tex, 1, BYREF_ARG(pos), &mtx, skin, VC(s32, VC(Obj *, self, 39), 6), 0, 0);
        }
        FUN_0017ea50();
        FUN_00172898();
        c4_set(&off, 0, 0, 0, 0);
        FUN_00172608(&off);
    }
    FUN_002576d8(VC(Obj *, self, 39), -2, -2, -2, -2);
    FUN_00257858(VC(Obj *, self, 39), -2, -2, -2, -2);
}
