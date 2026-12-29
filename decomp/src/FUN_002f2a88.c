/* FUN_002f2a88: aterrissagem/impacto de um inimigo: grito, limite de altura e efeito
 * conforme os dados do personagem. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
struct Ref {
    V3 pos;                 /* 0x00 */
    s32 fC;
    u32 flags;              /* 0x10 */
    V3 v14;                 /* 0x14 */
};
struct Self {
    char *vt;               /* 0x000 */
    char p4[0x28];
    char *name;             /* 0x02C */
    char p30[0x45C];
    s32 f48C;               /* 0x48C */
    char p490[0x3C];
    s32 f4CC;               /* 0x4CC */
    char p4D0[0x30];
    s32 f500;               /* 0x500 */
};
struct Rng { u32 seed; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }

extern struct Rng D_003F7278;
extern Obj *D_003F7540;
extern char D_003E8A18[];
extern char D_003E8A28[];
extern char D_003E8A40[];
extern char D_003E8A50[];
extern V3 D_004D5838[];

extern void gads_manager_create(void);
extern void FUN_00165dd8(V3 *, s32);
extern Str *string_key_make(Str *out, const char *key);
extern void ScriptActor_v30(struct Self *, struct Ref *);
extern void FUN_002cae10(struct Self *, const char *);
extern s32 FUN_002cb4b0(struct Self *);
extern void FUN_002f0b60(struct Self *, s32);
extern void FUN_002f25e8(struct Self *);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

#define QUERY(r, slot, table, row, col, a, b, c) { \
    Obj *o_ = datamgr(); \
    struct VEnt *e_ = &o_->vt[slot]; \
    char *p_ = (char *)o_ + e_->delta; \
    FUN_001a74d8(&a, table); \
    FUN_001a74d8(&b, row); \
    FUN_001a74d8(&c, col); \
    r = ((s32 (*)(void *, Str *, Str *, Str *))e_->fn)(p_, &a, &b, &c); \
}

static inline s32 query(s32 slot, const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[slot];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline s32 rnd(u32 n)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (D_003F7278.seed >> 16) % n;
}

static inline void hold(struct Self *self, f32 k, s32 *hit, f32 *z)
{
    f32 h;

    *hit = 1;
    h = vflt(vget(self, 0x148), 0x48) * k;
    *z = vflt(vget(self, 0x148), 0x58) - h;
    FUN_002f0b60(self, 0);
}

void boss_KillerFrost_v30(struct Self *self, struct Ref *ref)
{
    s32 ground = 0;
    s32 hit[1];
    f32 z;
    f32 h;

    if (self->f48C == 9 || self->f500) {
        if (self->f4CC != 1)
            return;
        if (ref->pos.z < 999999.0f)
            return;
        ground = 1;
    }
    if (ref->flags & 0x10)
        ref->pos.z *= 0.5f;
    ref->flags &= 0x83FFFFFF;
    ref->v14 = D_004D5838[0];
    if (rnd(100) < 50 && FUN_002cb4b0(self) && !ground) {
        if (rnd(100) < 50)
            FUN_002cae10(self, D_003E8A18);
        else
            FUN_002cae10(self, D_003E8A28);
    }
    hit[0] = 0;
    z = 0.0f;
    h = vflt(vget(self, 0x148), 0x58) - ref->pos.z;
    h /= vflt(vget(self, 0x148), 0x48);
    if (self->f4CC == 0) {
        if (h < 0.6f)
            hold(self, 0.6f, hit, &z);
    } else if (self->f4CC == 1) {
        if (h < 0.2f) {
            if (!ground)
                hold(self, 0.2f, hit, &z);
        }
    }
    if (ground) {
        s32 id = 0;

        FUN_002f25e8(self);
        { {
            Str a;
            Str b;
            Str c;
            s32 r;

            QUERY(r, 15, D_003E8A40, self->name, D_003E8A50, a, b, c)
            if (r)
                id = query(11, D_003E8A40, self->name, D_003E8A50);
        } }
        {
            V3 p = *(V3 *)vget(self, 0x8);

            FUN_00165dd8(&p, id);
        }
    }
    if (hit[0])
        ref->pos.z = z;
    ScriptActor_v30(self, ref);
}
