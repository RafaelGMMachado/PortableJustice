/* FUN_00256c10: desenho de um ator (hipótese): partículas sobre o modelo, passada de sombra e o modelo em si.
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
#ifdef __mips__
extern void FUN_00180e30(void *, s32);
#else
extern void FUN_00180e30(void *, long long);
#endif
extern s32 FUN_00180e10(void *, s32);
#ifdef __mips__
extern void FUN_00180f88(void *, void *, V3, s32, s32, V3 *, f32 *, void *, f32);
#else
extern void FUN_00180f88(void *, void *, BYREF(V3), s32, s32, V3 *, f32 *, void *, f32);
#endif
#ifdef __mips__
extern void FUN_00181338(void *, Mat34 *, s32, V3 *, f32 *, f32);
#else
extern void FUN_00181338(void *, Mat34 *, s32, V3 *, f32, f32 *);
#endif
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s16, s32);
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
#endif
extern Obj *handle_target(void *);
#ifdef __mips__
extern s32 FUN_001804c8(void *, s32, f32, f32, Mat34 *, s32, void *, s32);
#else
extern s32 FUN_001804c8(f32, f32, void *, s32, Mat34 *, s32, void *, s32);
#endif
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00172608(C4 *);
extern f32 visibility_at(s32, V3 *);
extern void FUN_00172050(f32);
extern void FUN_0017e9c8(s32);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3, Mat34 *, void *, s32, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
#endif
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);
extern void FUN_002576d8(Obj *, s32, s32, s32, s32);
extern void FUN_00257858(Obj *, s32, s32, s32, s32);
extern void debug_print(s32, ...);

/* chamada virtual: T = tipo devolvido, n = índice na vtable. O acesso é *(VE **)_o, não _o->vt: como campo
 * de struct, o gcc supõe que não há alias com `n` (pilha) e adianta a leitura. */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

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

void FUN_00256c10(Obj *self, Mat34 *src, s32 arg2, s32 arg3)
{
    Obj *mdl;
    s32 shadow;
    f32 ground;
    f32 z;
    u32 col;
    Mat34 mtx;
    V3 pos;

    if (0) /* chamada morta: só reserva a área de argumentos */
        debug_print(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    mdl = VC(Obj *, self, 39);
    if (VC(void *, mdl, 2) == 0)
        return;
    if (VC(void *, mdl, 4) == 0)
        return;
    lib_memset(&mtx, 0, sizeof(mtx));
    if (src)
        mtx = *src;
    else
        FUN_00259510(self, &mtx);
    pos = *VC(V3 *, self, 1);
    pos.z += VC(f32, self, 7) * 0.5f;

    if (VC(u32, mdl, 12) != 0) {
        s32 max;
        s32 n;
        u32 c;
        s32 count;
        u32 seed;
        s32 fails;
        s32 i;

        fails = 0;
        i = 0;
        c = VC(u32, mdl, 12);
        n = FUN_00180d48(VC(void *, mdl, 2));
        {
            void *anim = VC(void *, mdl, 2);
            s32 frame = VC(s32, mdl, 6);

            FUN_00180e30(anim, frame);
        }
        seed = D_003F7278;
        max = 50;
        count = *imin(&max, &n);
        D_003F7278 = 0xFF00FF;
        while (i < count) {
            s32 idx = (s32)rnd() % (n - 1);

            if (FUN_00180e10(VC(void *, mdl, 2), idx)) {
                V3 out;
                f32 h;
                f32 y;
                void *tex;

                fails = 0;
                v3_set(&out, 0.0f, 0.0f, 0.0f);
                tex = VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11);
                if (tex != D_00498810) {
                    void *an = VC(void *, mdl, 2);
                    V3 p = *VC(V3 *, self, 1);
                    s32 ang = VC(s32, self, 3);

#ifdef __mips__
                    FUN_00180f88(an, tex, p, ang, idx, &out, &h, 0, VC(f32, self, 15));
#else
                    FUN_00180f88(an, tex, BYREF_ARG(p), ang, idx, &out, &h, 0, VC(f32, self, 15));
#endif
                } else {
#ifdef __mips__
                    FUN_00181338(VC(void *, mdl, 2), &mtx, idx, &out, &h, 1.0f);
#else
                    FUN_00181338(VC(void *, mdl, 2), &mtx, idx, &out, 1.0f, &h);
#endif
                }
                i++;
                y = h;
#ifdef __mips__
                face_sprite_add(out, -12.856f, y + FUN_00142d50(D_003F736C << 10) * 250.0f, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, c >> 24, D_003FAC0C, D_003F736C << 6, 7);
#else
                face_sprite_add(BYREF_ARG(out), -12.856f, y + FUN_00142d50(D_003F736C << 10) * 250.0f, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF, c >> 24, D_003FAC0C, D_003F736C << 6, 7);
#endif
            } else {
                if (++fails == 5) {
                    fails = 0;
                    i++;
                }
            }
        }
        D_003F7278 = seed;
    }

    shadow = 0;
    ground = VC(f32, mdl, 16);
    if (VC(s32, VC(Obj *, self, 38), 10))
        ground = VC(f32, VC(Obj *, handle_target(VC(void *, VC(Obj *, self, 38), 6)), 39), 16);
    z = VC(V3 *, self, 1)->z - ground;
    if (((VC(s32, mdl, 14) ^ 1) & 1) && z < 432.0f && z + VC(f32, self, 7) >= 0.0f) {
        void *anim;
        Mat34 *pm;

        VC(s32, mdl, 14);
        anim = VC(void *, mdl, 2);
        pm = &mtx;
#ifdef __mips__
        shadow = FUN_001804c8(anim, arg3, ground, self->b10, pm, VC(s32, mdl, 6),
                              VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11), 0);
#else
        shadow = FUN_001804c8(ground, self->b10, anim, arg3, pm, VC(s32, mdl, 6), VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11), 0);
#endif
    }
    col = VC(u32, mdl, 10);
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
            f32 g = VC(f32, mdl, 16);
            f32 half = VC(f32, self, 7) * 0.5f;
            f32 k;

            k = -(__builtin_fabsf(p.z - g + half) / fabs_(D_004D5B18.z));
            nrm = D_004D5B18;
            v3_set(&d, k * nrm.x, k * nrm.y, 0.0f);
            v3_set(&base, p.x, p.y, VC(f32, mdl, 16));
            v3_add(&d, &base);
            FUN_00172050(visibility_at(D_003F7368, &d));
        }
        FUN_0017e9c8((s32)((f32)((col >> 24) & 0xFF) / 255.0f * 128.0f));
        {
            void *anim = VC(void *, mdl, 2);
            void *tex = VC(void *, mdl, 4);
            void *skin = VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11);
            s32 frame = VC(s32, mdl, 6);

#ifdef __mips__
            gs_send_registers(anim, tex, arg2, pos, &mtx, skin, frame, shadow, 0);
#else
            gs_send_registers(anim, tex, arg2, BYREF_ARG(pos), &mtx, skin, frame, shadow, 0);
#endif
        }
        FUN_0017ea50();
        FUN_00172898();
        c4_set(&off, 0, 0, 0, 0);
        FUN_00172608(&off);
    }
    FUN_002576d8(mdl, -2, -2, -2, -2);
    FUN_00257858(mdl, -2, -2, -2, -2);
}
