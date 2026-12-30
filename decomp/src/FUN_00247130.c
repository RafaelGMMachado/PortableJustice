/* FUN_00247130 (SpellBCScream): a cada 10 quadros (ou sempre, com now) fere e empurra quem esta no cone do
   grito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Actor { VE *vt; } Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Scream {
    s32 x00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
} Scream;

typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern s32 D_003A9DE8[];
extern char D_003F8978[];

extern f32 FUN_0019f790(Scream *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3, s32, f32, f32, s64, List *, f32, s32, s32, s32, s32);
#else
extern void FUN_00322348(BYREF(V3), f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern s32 lib_fixunssfsi(f32);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void list_free_all(List *);

static inline V3 *o_pos(Actor *o)
{
    return ((V3 *(*)(void *))o->vt[1].f)((char *)o + o->vt[1].d);
}

static inline s32 o_yaw(Actor *o)
{
    return ((s32 (*)(void *))o->vt[3].f)((char *)o + o->vt[3].d);
}

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Scream *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(Scream *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline V3 v3_norm(V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

void FUN_00247130(Scream *self, s32 now)
{
    s32 step = 10;

    if (now || D_003F736C % step == 0) {
        List list;
        V3 v;
        V3 u;
        s64 mask;
        Node *it;
        f32 dmg = FUN_0019f790(self) * (1.0f / 60.0f);
        f32 r = fmin_(240.0f, stat(self, D_003F8978) * 12.0f);

        list.head = 0;
        mask = ((s64)0xB002 << 22) | 0x300;
        FUN_00181bb8(&mask);
        v = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(v, o_yaw(self->o), r, 45.0f, (s64)0x9000 << 21, &list, 0.0f, 0, 0, 0, 0);
#else
        FUN_00322348(BYREF_ARG(v), r, o_yaw(self->o), 45.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#endif
        FUN_00181bd0();
        for (it = list.head; it; it = it->next) {
            Actor *t = it->obj;

            {
                V3 *p = o_pos(t);

                v3_sub3(&v, p, o_pos(self->o));
            }
            u = v3_norm(&v);
            v3_scale(&v, level(self) * 50.0f);
            if (D_003F736C % 60)
                FUN_001acd30(t, self->o, self->def->name);
            FUN_00163408(step * dmg, step * dmg, t, self->o, 0x8400000, 0, 0, 0, &v);
        }
        list_free_all(&list);
    }
}
