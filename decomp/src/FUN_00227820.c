/* FUN_00227820 (SpellPinball): estado 0: lista ate dez inimigos a vista em volta do dono e toca a preparacao; quando ela
   acaba, passa ao estado 1. Nomes sao hipoteses. */

#include "../include/function_names.h"
asm(".extern D_003F8D58, 4");

#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

typedef struct StrRef { char *p; } StrRef;

typedef struct S64Ref { s64 v; } S64Ref;

typedef void *(*PFP)(void *);

typedef f32 (*PFF)(void *);

typedef s32 (*PFI)(void *);

typedef struct SpellPinball {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 timer;              /* 0x38 */
    s32 max;                /* 0x3C */
    s32 count;              /* 0x40 */
    s32 hits;               /* 0x44 */
    s32 cur;                /* 0x48 */
    s32 back;               /* 0x4C */
    Handle target[10];      /* 0x50 */
    V3 home;                /* 0x78 */
    V3 from;                /* 0x84 */
    void *anim;             /* 0x90 */
    void *sound;            /* 0x94 */
} SpellPinball;

typedef SpellPinball Self;

extern Forced D_003F7F60;

extern s32 D_003F736C;

extern s32 D_003A9DE8[];

extern Actor *D_003F9A8C;

extern s32 D_003F7368;

extern S64Ref D_003F7D88;

extern void handle_set(Handle *, void *);

extern void list_free_all(void *);

extern s64 actor_get_flags(void *);

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);

extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);

extern f32 sqrtf(f32);  /* FUN_0036e610 */

extern s32 lib_fixunssfsi(f32);

#ifdef __mips__
extern void FUN_00322348(f32, f32, V3 *, s32, s64, List *, f32, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif

extern StrRef D_003F8D58;

extern char D_003F8978[];

extern char D_003D8E40[];

extern void FUN_002276a8(Self *, s32);

extern void FUN_002274c8(Self *);

#ifdef __mips__
extern f32 FUN_001bc138(s32, V3 *, V3 *, f32, s32);
#else
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);
#endif

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_norm(V3 *v) { v3_scale(v, rsqrt(v3_dot(v, v))); }

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline void list_free(List *l) { list_free_all(l); }

void FUN_00227820(Self *self)
{
    if (self->count)
        FUN_002276a8(self, 0);
    if (!self->end) {
        List list;
        V3 pos;
        s64 saved = D_003F7D88.v;
        Node *n;
        f32 r;
        s32 k;

        D_003F7D88.v = 0x40820200;
        list.head = 0;
        r = fmax_s(150.0f, stat(self, D_003F8978) * 12.0f);
        pos = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(r, -1.0f, &pos, o_yaw(self->o), (s64)0x8000 << 21, &list, 0.0f, 0, 1, 0, 0);
#else
        FUN_00322348(&pos, r, o_yaw(self->o), -1.0f, 0.0f, (s64)0x8000 << 21, &list, 0, 1, 0, 0);
#endif
        D_003F7D88.v = saved;
        n = list.head;
        self->max = (s32)stat(self, D_003D8E40);
        pos = *o_pos(self->o);
        pos.z += 24.0f;
        for (; n; n = n->next) {
            V3 p;
            V3 d;
            V3 u;
            f32 len;
            f32 t;

            p = *o_pos(n->obj);
            p.z += fmin_s(o_tall(n->obj) * 0.5f, 24.0f);
            v3_sub(&d, &p, &pos);
            len = v3_len(&d);
            v3_norm(&d);
            u = d;
#ifdef __mips__
            t = FUN_001bc138(D_003F7368, &pos, &d, len, 7);
#else
            t = FUN_001bc138(D_003F7368, &pos, &d, 7, len);
#endif
            if (t < 0.0f || t > len - o_rad(n->obj)) {
                Actor *q = n->obj;

                if (q != D_003F9A8C && !(actor_get_flags(q) & ((s64)0x8000 << 24))) {
                    handle_set(&self->target[self->count], q);
                    self->count++;
                    if (self->count >= 10)
                        break;
                }
            }
        }
        k = FUN_001f4ba0(self->o, D_003F8D58.p, D_003F8D58.p, 1, 0x802, &self->anim, 0.02f);
        self->end = D_003F736C + k;
        FUN_002274c8(self);
        list_free(&list);
    } else if (D_003F736C >= self->end) {
        self->state = 1;
    }
}
