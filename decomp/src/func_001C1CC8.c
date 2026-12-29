/* func_001C1CC8: passo de desenho do personagem: decide se aparece, posiciona a sombra/efeitos e desenha o modelo.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][3]; } Mtx;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VEntry;
typedef struct { VEntry *vt; } Obj;
typedef struct Elem { char pad0[0x2C]; VEntry *vt; } Elem;
typedef struct Node { char pad0[0xC]; Elem *elem; } Node;
typedef struct { void *list; Node *node; s32 pad8[4]; } Iter;
typedef struct Self {
    VEntry *vt;
    s16 yaw; s16 pad6;
    char pad8[0x5C];
    f32 height;                 /* 0x64 */
    char pad68[0x40];
    char fA8[0x2C0];
    s32 hero;                   /* 0x368 */
    char pad36C[0x74];
    s32 hidden;                 /* 0x3E0 */
    char pad3E4[0xB0];
    f32 groundZ;                /* 0x494 */
    s32 pad498;
    void *shadow;               /* 0x49C */
    void *glow;                 /* 0x4A0 */
    char pad4A4[0x380];
    char effects[4];            /* 0x824 */
} Self;
typedef struct { char pad0[0xC]; Self *owner; } Focus;
typedef struct { s32 first; char pad[0x20]; } Tail;

extern s32 D_003F786C, D_003F7874, D_003FAC34;
asm(".extern D_003FACA8, 16");  /* fora da area do gp, como no original */
extern s32 D_003FACA8[2];
extern s8 D_003F78C8, D_003FABA0;
extern u32 D_003FB1C4;
extern V3 D_006BC8F0;
extern Mtx D_006BC800;
extern Focus *D_006C3004;
extern Tail D_006C2ED0;

extern s32 FUN_001816a0(s32);
extern s32 player_is_present(s32);
extern void FUN_001c34f0(Self *, s32, s32);
extern s32 actor_get_flags(Self *);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00172608(void *);
extern void FUN_00143018(Mtx *, V3 *, s16);
#ifdef __mips__
extern void FUN_0017e048(void *, V3 *, s32, void *, s32, Mtx *, f32);
#else
extern void FUN_0017e048(void *, V3 *, s32, void *, f32, s32, Mtx *);
#endif
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_00112d58(void *, Mtx *);
#ifdef __mips__
extern void FUN_00174ce0(Iter *, void *, s32);
#else
extern void FUN_00174ce0(Iter *, void *, long long);
#endif
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern s32 FUN_00276ff8(Self *, void *, void *, void *, s32);
extern void FUN_001f7d58(Tail *);
extern void FUN_00199b30(void *, u32, s32, f32);
extern void FUN_00172898(void);

static inline void *vcall(void *o, VEntry *e) { return e->fn((char *)o + e->delta); }
static inline void *vc(void *o, s32 n) { VEntry *e = &((Obj *)o)->vt[n]; return e->fn((char *)o + e->delta); }
static inline Obj *model(Self *s) { return (Obj *)vc(s, 39); }
static inline V3 *where(Self *s) { return (V3 *)vc(s, 1); }
static inline void set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
typedef struct { V3 d; s32 p0; V3 axis; s32 p1; } Depth;
/* pilha: o original reaproveita os mesmos espacos em blocos diferentes */
typedef union { Depth dep; char b[8]; V3 p; Iter it; char size[0x30]; } Tmp;
typedef union { Mtx m; Depth dep; } MtxTmp;

#ifdef __mips__
#define KEEP(x) __asm__("" : : "f"(x) : "memory")
#else
#define KEEP(x) ((void)(x))
#endif

static inline f32 depth(Depth *t, V3 *p)
{
    set(&t->d, p->x - D_006BC8F0.x, p->y - D_006BC8F0.y, p->z - D_006BC8F0.z);
    set(&t->axis, D_006BC800.m[0][2], D_006BC800.m[1][2], D_006BC800.m[2][2]);
    return t->d.x * t->axis.x + t->d.y * t->axis.y + t->d.z * t->axis.z;
}
static inline s32 near(Depth *t, Self *s, f32 lim) { return depth(t, where(s)) < lim; }
static inline s32 taken(s32 hero) { return D_003FACA8[hero]; }
static inline void clear(Mtx *m) { lib_memset(m, 0, 0x30); }

void Player_v24(Self *self)
{
    V3 pad;
    Tmp u;
    MtxTmp m1;
    Mtx m2;
    V3 zero;
    Node *n;

    vc(vc(self, 42), 7);
    if (!D_003F786C && !D_003F7874 && !taken(self->hero) && !FUN_001816a0(self->hero) && !D_003F78C8 && player_is_present(self->hero))
        FUN_001c34f0(self, 0, 1);
    if (FUN_001816a0(self->hero) && near(&u.dep, self, 84.0f)) return;
    if (D_003FABA0) return;
    if (!D_003FAC34) return;
    if (actor_get_flags(self) & 0x800000) {
        lib_memset(u.b, 0, 8);
        FUN_00172608(u.b);
    }
    if (self->shadow) {
        clear(&m1.m);
        clear(&m2);
        u.p = *where(self);
        u.p.z = self->groundZ;
        zero.x = 0; zero.y = 0; zero.z = 0;
        FUN_00143018(&m1.m, &u.p, self->yaw);
        self->groundZ = self->height;
#ifdef __mips__
        FUN_0017e048(vc(model(self), 2), &zero, 0, self->fA8, 14, &m2, 1.0f);
#else
        FUN_0017e048(vc(model(self), 2), &zero, 0, self->fA8, 1.0f, 14, &m2);
#endif
        FUN_00141618(&m2, &m2, &m1.m);
        FUN_00112d58(self->shadow, &m2);
    }
    FUN_00174ce0(&u.it, self->effects, 0);
    for (n = u.it.node; n; n = u.it.node) {
        Elem *e = n->elem;
        vcall(e, &e->vt[5]);
        FUN_00174dc8(&u.it);
    }
    FUN_00174d78(&u.it, 2);
    if (!self->hidden) {
        s32 r;
        void *a = vc(model(self), 2);
        void *b = vc(model(self), 4);
        FUN_00276ff8(self, a, b, self->shadow, 0);
        {
            /* O jogo compara e nao usa o resultado: os dois bracos sao iguais e o cc1 so os junta depois da alocacao. */
            V3 *p = where(self);
            f32 l = 360.0f;

            if (__builtin_fabsf(depth(&m1.dep, p)) < l) { KEEP(l); } else { KEEP(l); }
        }
        r = 0; if ((!D_006C3004 && !self) || (D_006C3004 && D_006C3004->owner == self)) r = 1;
        if (r && D_006C2ED0.first) FUN_001f7d58(&D_006C2ED0);
        if (self->glow) FUN_00199b30(self->glow, D_003FB1C4, 1, 0.015f);
    }
    FUN_00172898();
}
