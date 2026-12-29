#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Mgr;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct Obj { struct VEnt *vt; } Obj;

extern Mgr *D_003F7540;
extern u32 D_003F7278;
extern char D_003CDFF8[];
extern char D_00575A21[];
extern char D_003CE728[];
extern char D_003CE738[];
extern char D_003CE748[];
extern char D_003CE758[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s64 actor_get_flags(void *o);
extern s32 FUN_00188b10(void *o, const char *name, s32 idx);
extern void FUN_002a3b68(Obj *o);
extern void FUN_002539c8(u32 i, Obj *o);
extern void FUN_0026b5b0(u32 i, Obj *o);

static inline Mgr *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

typedef s32 (*HasFn)(void *, Str *, Str *, Str *);

#define HAS(col) ({ \
    Mgr *o_ = datamgr(); \
    struct VEnt *e_ = &o_->vt[15]; \
    char *p_ = (char *)o_ + e_->delta; \
    Str *pb_, *pc_; \
    str_init(&s0, D_003CDFF8); \
    pb_ = &s1; \
    str_init(pb_, D_00575A21); \
    pc_ = &s2; \
    str_init(pc_, col); \
    ((HasFn)e_->fn)(p_, &s0, pb_, pc_); \
})

static inline f32 query(Str *a, Str *b, Str *c, const char *col)
{
    Mgr *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;

    string_key_make(a, D_003CDFF8);
    string_key_make(b, D_00575A21);
    string_key_make(c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c);
}

static inline V3 *vpos(Obj *o)
{
    struct VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 chance(f32 p)
{
    return rnd() < (u16)(s32)(p * 65535.0f);
}

/* Sorteia, pelas chances da tabela de dados, o que o objeto solta (nomes sao hipoteses). */
void FUN_00165500(Obj *self)
{
    s32 skip;
    s32 n;
    f32 v;
    Str s0, s1, s2;
    Str q0, q1, q2, r0, r1, r2;

    if (!(actor_get_flags(self) & ((s64)0x8000 << 21)))
        return;
    if (actor_get_flags(self) & 0x40000000)
        return;
    if (actor_get_flags(self) & ((s64)0x8000 << 23))
        return;
    skip = 0;
    if ((actor_get_flags(self) & ((s64)0x8000 << 27)) || (actor_get_flags(self) & ((s64)0x8000 << 28)))
        skip = 1;
    n = FUN_00188b10(self, D_003CE728, 0);
    v = 0.0f;
    {
        if (HAS(D_003CE738))
            v = query(&q0, &q1, &q2, D_003CE738);
    }
    if (n != -1 && (n == 1 || chance(v))) {
        v = 0.0f;
        {
            if (HAS(D_003CE748))
                v = query(&r0, &r1, &r2, D_003CE748);
        }
        if (chance(v)) {
            if (!skip) {
                V3 *pos = (V3 *)&s0;

                *pos = *vpos(self);
                pos->z += 25.0f;
                FUN_002a3b68(self);
            }
        } else {
            {
                if (HAS(D_003CE758))
                    v = query(&q0, &q1, &q2, D_003CE758);
            }
            if (chance(v)) {
                FUN_002539c8(rnd() % 3, self);
            } else if (!skip) {
                FUN_0026b5b0(rnd() % 6, self);
            }
        }
    }
}
