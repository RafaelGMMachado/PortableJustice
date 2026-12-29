/* FUN_00301d58: irma da FUN_00303278 (arma de raio). Liga/desliga o som quando a voz termina; ligada, aponta o raio
 * pela mao do ator, acha o que ele atinge e encurta ate nao bater no cenario; desligada, vira o ator para o alvo.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
    s16 ang;        /* 0x4 */
} Obj;

typedef struct Self {
    s32 limite;     /* 0x0 */
    s32 alvo;       /* 0x4 */
    s32 h8;
    s32 voz;        /* 0xC */
    s32 fonte;      /* 0x10 */
    char p14[0x38];
    V3 pos;         /* 0x4C */
    V3 dir;         /* 0x58 */
    s32 ativo;      /* 0x64 */
    s32 curto;      /* 0x68 */
    s32 som;        /* 0x6C */
} Self;

typedef struct Slot {
    char pad0[0x70];
    Obj *obj;       /* 0x70 */
    char pad74[0x44];
} Slot;

typedef struct Osso {
    char pad0[0xC];
    V3 a;           /* 0xC */
    char pad18[0xC];
    V3 b;           /* 0x24 */
} Osso;

asm(".extern D_003F9D10, 4");
asm(".extern D_003F9D14, 4");
extern char D_003F9D08[];
extern struct { char *p; } D_003F9D10;
extern char *D_003F9D14;
extern struct { char *p; } D_003F9D18;
extern struct { s32 n; } D_003F85F8;
extern s32 D_003F736C;
extern s32 D_003F7368;
extern Slot D_006C2D60[];

extern s32 FUN_00108860(s32, s32, s32, s32);
extern s32 FUN_00108660(s32, s32, f32);
extern s32 lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(s32, Obj *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern s32 FUN_001ccca8(s32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00189318(Osso *, Obj *, s32);
extern f32 FUN_001bc918(s32, V3 *, V3 *, f32, void *, void **, s32, s32, s32, s32, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 FUN_001c5090(V3 *, f32);
extern void FUN_00302448(Self *, Obj *, V3 *, f32);
extern void FUN_00303048(Self *, Obj *);
extern Obj *handle_target(s32 *);
extern void FUN_002fabc8(Obj *, V3 *, f32);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3scale(V3 *r, V3 *a, f32 k) {
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3add(V3 *r, V3 *a, V3 *b) {
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3muls(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline f32 v3dot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 rsqrt_approx(f32 v) {
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

static inline s32 vale(s32 *h) {
    return *h != 0;
}

typedef union {
    struct {
        Osso m __attribute__((aligned(16)));
        V3 a __attribute__((aligned(16)));
        V3 b __attribute__((aligned(16)));
        V3 c __attribute__((aligned(16)));
        V3 d __attribute__((aligned(16)));
        V3 g __attribute__((aligned(16)));
        V3 e __attribute__((aligned(16)));
        V3 f __attribute__((aligned(16)));
    } x;
    struct {
        V3 w __attribute__((aligned(16)));
        V3 r __attribute__((aligned(16)));
    } y;
} Quadro;

s32 TheKeyStateAttack_StreamAttack_v5(Self *self, Obj *o) {
    Quadro u;
    void *atingido;
    V3 *w;

    if (self->voz != 0 &&
        !FUN_00108860(CALL0(s32, CALL0(Obj *, CALL0(Obj *, o, 0x120), 0x40), 0x58), self->fonte, self->voz, 1)) {
        self->voz = 0;
        self->ativo ^= 1;
        if (self->ativo != 0) {
            s32 i;
            f32 vol = 1.0f;

            FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D10.p, 1), o, vol);
            self->som = FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D14, 1), o, vol);
            FUN_001a36b8(self->som);
            self->voz = FUN_00108660(self->fonte, 3, self->curto ? 3.4166667f : 3.8833334f);
            for (i = 0; i < D_003F85F8.n; i++) {
                if (FUN_001ccca8(i)) {
                    Obj *h = D_006C2D60[i].obj;

                    ((void (*)(void *, s32))VT(h, 0x48)->fn)((char *)h + VT(h, 0x48)->d, 1);
                }
            }
        } else {
            FUN_001a4038(self->som);
            self->som = -1;
            FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D18.p, 1), o, 1.0f);
        }
    }
    if (self->ativo != 0) {
        f32 t, k, len;

        FUN_00189318(&u.x.m, o, 0x10);
        v3set(&u.x.b, u.x.m.b.x, u.x.m.b.y, u.x.m.b.z);
        v3set(&u.x.a, u.x.m.a.x, u.x.m.a.y, u.x.m.a.z);
        self->pos = u.x.b;
        v3set(&u.x.b, u.x.a.x * 1000.0f, u.x.a.y * 1000.0f, u.x.a.z * 1000.0f);
        self->dir = u.x.b;
        atingido = 0;
        u.x.b = *CALL0(V3 *, o, 0x8);
        u.x.b.z = self->pos.z;
        u.x.c = self->dir;
        t = FUN_001bc918(D_003F7368, &u.x.b, &u.x.c, 1.0f, o, &atingido, 3, 0, 1, 0, 1);
        if (atingido != 0) {
            if (actor_get_flags(atingido) & ((s64)0xA000 << 20))
                FUN_00163408(120.0f, 120.0f, atingido, o, 0x10000080, 0, 0, 0, 0);
            else if (actor_get_flags(atingido) & ((s64)0x8000 << 21))
                FUN_00163408(0.0f, 0.0f, atingido, o, 0x10000080, 0, 0, 0, 0);
        }
        if (0.0f <= t)
            v3muls(&self->dir, t);
        u.x.c = self->dir;
        len = 1000.0f;
        v3muls(&u.x.c, rsqrt_approx(v3dot(&u.x.c, &u.x.c)));
        u.x.d = u.x.c;
        k = 1.0f;
        do {
            v3scale(&u.x.e, &u.x.c, len);
            v3scale(&u.x.g, &u.x.e, k);
            v3add(&u.x.d, &self->pos, &u.x.g);
            if (!FUN_001c5090(&u.x.d, 0.5f)) {
                v3scale(&u.x.f, &u.x.c, len);
                v3scale(&u.x.g, &u.x.f, k + 0.1f);
                u.x.c = u.x.g;
                break;
            }
            k -= 0.025f;
        } while (0.0f < k);
        self->dir = u.x.c;
        FUN_00302448(self, o, &u.x.a, t);
    } else {
        FUN_00303048(self, o);
        w = &u.y.w;
        w->x = 0.0f;
        w->y = 0.0f;
        w->z = 0.0f;
        if (vale(&self->alvo)) {
            Obj *a = handle_target(&self->alvo);
            V3 *p = CALL0(V3 *, a, 0x8);
            V3 *q = CALL0(V3 *, o, 0x8);
            v3set(&u.y.r, p->x - q->x, p->y - q->y, p->z - q->z);
            *w = u.y.r;
            FUN_002fabc8(o, w, 0.4f);
        }
    }
    return D_003F736C < self->limite;
}
