/* FUN_002b8770: prende um objeto a quem o segura: encosta o objeto na frente do dono, liga as marcas e guarda a
 * matriz do objeto no espaço do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
struct VE { s16 d; s16 i; void *f; };
typedef struct Str { s32 a; s32 b; } __attribute__((aligned(16))) Str;
struct Ref { s32 p0[3]; s32 alive; };
typedef struct Handle { struct Ref *ref; } Handle;
typedef struct Obj { char *vt; s16 yaw; char p6[0x26]; const char *name; } Obj;
struct Self {
    char *vt;
    Handle h;       /* 0x04 */
    s32 f8;
    char pC[0x38];
    s32 fixed;      /* 0x44 */
    s32 f48;
    Mat mat;        /* 0x4C */
    V3 off;         /* 0x7C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVPP)(void *, void *, void *);
typedef void (*PFVI)(void *, s32);
typedef void (*PFVVI)(void *, void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)

extern struct { Obj *p; } D_003F7540;
extern char D_003E5EF8[];
extern char D_003E5F60[];
extern char D_003E5F70[];
extern char D_003E5F88[];
extern char D_003E5F98[];

extern void FUN_00141618(Mat *, Mat *, Mat *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001430c8(Mat *, V3 *, s32, f32);
extern void FUN_001438e0(Mat *, Mat *);
extern void gads_manager_create(void);
#ifdef __mips__
extern void FUN_0017e048(void *, V3 *, s32, void *, s32, Mat *, f32);
#else
extern void FUN_0017e048(void *, V3 *, s32, void *, f32, s32, Mat *);
#endif
extern void FUN_00181ce8(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern Str *string_key_make(Str *out, const char *key);
extern void *handle_target(void *);
extern s32 lib_fixunssfsi(f32);
extern void *lib_memset(void *, s32, s32);
extern s32 lib_strcasecmp(const char *, const char *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline s32 valid(Handle *h)
{
    s32 r = 0;

    if (h->ref)
        r = h->ref->alive != 0;
    return r;
}
static inline void mzero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
static inline Obj *hget(Handle *h) { return handle_target(h); }
static inline Obj *datamgr(void)
{
    if (D_003F7540.p == 0)
        gads_manager_create();
    return D_003F7540.p;
}
static inline s32 has2(Str *a, Str *b, struct Self *self)
{
    char *o = (char *)datamgr();
    struct VE *e = VENT(o, 0x90);
    char *p = o + e->d;

    string_key_make(a, D_003E5EF8);
    {
        Str *k = b;
        string_key_make(k, hget(&self->h)->name);
        return ((s32 (*)(void *, Str *, Str *))e->f)(p, a, k);
    }
}
static inline s32 getb(Str *a, Str *b, Str *c, const char *row, const char *col)
{
    char *o = (char *)datamgr();
    struct VE *e = VENT(o, 0x58);
    char *p = o + e->d;

    string_key_make(a, D_003E5EF8);
    string_key_make(b, row);
    string_key_make(c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->f)(p, a, b, c);
}

static inline void v3copy(V3 *r, V3 *a) { *r = *a; }

void StandardMaster_v4(struct Self *self, Obj *who, Obj *obj)
{
    s32 loose;
    union {
        struct { V3 d; f32 p0; V3 p; f32 p1; V3 t; f32 p2; V3 u; } s;
        struct { Mat a, b; f32 p0[4]; V3 pos; f32 p1; Mat c; } m;
        struct { Str a, b, c, d, e, f, g; } k;
    } l;

    VCALL(PFVPP, self, 0x10, who, obj);
    if (!valid(&self->h))
        return;
    if (!lib_strcasecmp(hget(&self->h)->name, D_003E5F60) && !lib_strcasecmp(who->name, D_003E5F70)) {
        V3 *dp;

        v3set(&l.s.p, FUN_00142c98(who->yaw), FUN_00142d50(who->yaw), 0.0f);
        v3set(&l.s.d, -l.s.p.x, -l.s.p.y, l.s.p.z);
        dp = &l.s.d;
        v3scale(dp, dp, rsqrt_approx(l.s.d.x * l.s.d.x + l.s.d.y * l.s.d.y + l.s.d.z));
        v3copy(&l.s.p, dp);
        {
            V3 *q = POS(who);

            v3scale(&l.s.t, &l.s.d, 78.0f);
            v3sub(&l.s.p, q, &l.s.t);
            v3set(&l.s.t, l.s.d.y, -l.s.d.x, 0.0f);
            v3scale(&l.s.u, &l.s.t, -18.3f);
            v3add(&l.s.p, &l.s.p, &l.s.u);
            v3scale(&l.s.u, &l.s.d, 15.2f);
            v3add(&l.s.p, &l.s.p, &l.s.u);
            l.s.p.z += 30.9f;
        }
        VCALL(PFV, hget(&self->h), 0x10, &l.s.p);
    }
    self->fixed = 0;
    self->f8 = 1;
    loose = 0;
    if (has2(&l.k.a, &l.k.b, self)) {
        const char *name = hget(&self->h)->name;

        if (getb(&l.k.e, &l.k.f, &l.k.g, name, D_003E5F88))
            loose = 1;
        else
            loose = 0;
    }
    if (loose) {
        self->f48 = 0;
        self->fixed = 1;
    }
    if (!(actor_get_flags(hget(&self->h)) & 0x10))
        FUN_00181ce8(hget(&self->h));
    {
        Obj *o = hget(&self->h);

        FUN_00188fd0(o, actor_get_flags(hget(&self->h)) | 0x200);
    }
    VCALL(PFVI, vget(hget(&self->h), 0x138), 0x78, vint(vget(hget(&self->h), 0x138), 0x70) & 0xFD);
    VCALL(PFVVI, vget(vget(hget(&self->h), 0x120), 0x38), 0x30, hget(&self->h), 0x10);
    if (vget(vget(who, 0x138), 0x10)) {
        void *sk;
        Mat *pc;

        mzero(&l.m.a);
        mzero(&l.m.b);
        sk = vget(vget(who, 0x138), 0x10);
        l.m.pos = *POS(who);
#ifdef __mips__
        FUN_0017e048(sk, &l.m.pos, YAW(who), vget(vget(vget(who, 0x120), 0x40), 0x58), vint(self, 0x48), &l.m.b,
                     vflt(who, 0x78));
#else
        FUN_0017e048(sk, &l.m.pos, YAW(who), vget(vget(vget(who, 0x120), 0x40), 0x58), vflt(who, 0x78), vint(self, 0x48), &l.m.b);
#endif
        mzero(&l.m.c);
        pc = &l.m.c;
        l.m.pos = *POS(hget(&self->h));
        FUN_001430c8(pc, &l.m.pos, (s16)(YAW(hget(&self->h)) + 0x4000), vflt(hget(&self->h), 0x78));
        FUN_001438e0(&l.m.b, &l.m.b);
        FUN_00141618(&l.m.a, pc, &l.m.b);
        if (self->fixed) {
            f32 w = vflt(hget(&self->h), 0x28) * -0.4f;
            f32 h = vflt(hget(&self->h), 0x38);

            self->off.x = w - l.m.a.m[9];
            self->off.y = -(l.m.a.m[10] + 8.5f);
            if (h > 40.0f)
                self->off.z = l.m.a.m[11];
            else
                self->off.z = l.m.a.m[11] + 4.0f;
            if (!lib_strcasecmp(hget(&self->h)->name, D_003E5F98)) {
                self->off.z = l.m.a.m[11] - 60.0f;
                self->off.x -= 6.0f;
                self->off.y += 4.0f;
            }
        }
        self->mat = l.m.a;
        VCALL(PFV, self, 0x50, &l.m.a);
    }
    if (!vint(vget(hget(&self->h), 0x130), 0x50))
        VCALL(PFV, vget(hget(&self->h), 0x130), 0x38, hget(&self->h));
}
