/* FUN_002c1760: o personagem solta pedacos (um objeto por bit das mascaras do modelo), empurrados para longe de quem
 * bateu, e toca o som do material. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
struct VT0 { s16 off; s16 pad; void *ti; };

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    u8 p4[4];
    f32 radius;             /* 0x008 */
    u8 pC[0x2C - 0xC];
    char *surface;          /* 0x02C */
    u8 p30[0xCC - 0x30];
    s32 fCC;                /* 0x0CC */
    u8 pD0[0xF4 - 0xD0];
    f32 fF4, fF8;           /* 0x0F4 */
    u8 pFC[0x188 - 0xFC];
    f32 dt;                 /* 0x188 */
} Actor;
typedef struct Model { u8 p0[0x30]; u32 f30; } Model;

extern Any *D_003F7540;
extern struct { u32 s; } D_003F7280;
extern char D_003E6730[], D_003E6740[], D_003F9A30[], D_003F9A38[];

extern f32 sqrtf(f32);
extern void FUN_00143018(f32 (*)[3], V3 *, s32);
extern void gads_manager_create(void);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017b380(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern Key *string_key_make(Key *, char *);
#ifdef __mips__
extern Actor *Prop_construct_0029c728(void *, V3 *, void *, void *, s64, s32, f32 (*)[3]);
#else
extern Actor *Prop_construct_0029c728(void *, V3 *, void *, void *, TargetMask, s32, f32 (*)[3]);
#endif
#ifdef __mips__
extern Actor *PhProp_construct_0029e3b0(void *, V3 *, s32, void *, void *, s64, s32, s32, f32);
#else
extern Actor *PhProp_construct_0029e3b0(void *, V3 *, s32, void *, void *, TargetMask, s32, f32, s32);
#endif
extern void FUN_0029e7b0(void *, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void *lib_memset(void *, s32, s32);
extern s32 lib_sprintf(char *, const char *, ...);
extern s32 EffectFrozen_type(void);
extern void DummyActor_type(void);
extern void GameObject_type(void);

static inline void *vptr(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return e->fn((char *)o + e->delta); }
static inline u64 flags(Model *m) { return m->f30; } /* 64 bits: o jogo carrega com lwu */
static inline s32 vint(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return ((s32 (*)())e->fn)((char *)o + e->delta); }
static inline s64 vlong(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return ((s64 (*)())e->fn)((char *)o + e->delta); }
static inline f32 vflt(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return ((f32 (*)())e->fn)((char *)o + e->delta); }
static inline void vset(void *o, s32 n, s32 a) { VEnt *e = &((Any *)o)->vt[n]; e->fn((char *)o + e->delta, a); }
#define POS(o) ((V3 *)vptr(o, 1))
#define MODEL(o) vptr(o, 39)

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline void v3_norm(V3 *v) { v3_mul(v, 1.0f / v3_len(v)); }

static inline u32 rnd(void)
{
    D_003F7280.s = D_003F7280.s * 0x19660D + 0x3C6EF35F;
    return D_003F7280.s >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.0000152587890625f; }

static inline void *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, (void *)DummyActor_type, 1, p + vt->off, (void *)GameObject_type, p);
}

static inline void m_clear(f32 (*m)[3]) { lib_memset(m, 0, 0x30); }

static inline Any *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}
static inline s32 find(Key *a, Key *b, Key *c, char *name, char *field, char *table)
{
    Any *db = get_db();
    VEnt *e = &db->vt[12];
    char *self = (char *)db + e->delta;

    string_key_make(a, name);
    string_key_make(b, field);
    string_key_make(c, table);
    return ((s32 (*)())e->fn)(self, a, b, c);
}

void FUN_002c1760(Actor *self, s32 keep, char *hitter, f32 force)
{
    struct {
        V3 dir; s32 pad0;
        V3 push; s32 pad1;
        V3 from; s32 pad2;
        union { V3 v; Key k; } a;                   /* 0x30 */
        union { V3 v; Key k; } b;                   /* 0x40 */
        union { f32 m[4][3]; Key k; } c;            /* 0x50 */
        char name[128];                             /* 0x80 */
    } fr;
    f32 speed;
    s64 mask;
    s32 i;
    s32 silent;

    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    if (vptr(MODEL(self), 2) && flags(vptr(MODEL(self), 2)) == 0) {
        char *o = MODEL(self);
        VEnt *e = &((Any *)o)->vt[15];

        o += e->delta;
        ((void (*)(void *, u8))e->fn)(o, vint(MODEL(self), 14) | 1);
    }
    v3_set(&fr.dir, 0.0f, 0.0f, 0.0f);
    v3_set(&fr.push, 0.0f, 0.0f, 0.0f);
    v3_set(&fr.from, 0.0f, 0.0f, 0.0f);
    speed = 0.0f;
    if (hitter && !dcast(hitter)) {
        fr.a.v = *POS(self);
        fr.b.v = *POS(hitter);
        v3_sub(&fr.dir, &fr.a.v, &fr.b.v);
        v3_norm(&fr.dir);
        fr.from.x = POS(self)->x - fr.dir.x * self->radius;
        fr.from.y = POS(self)->y - fr.dir.y * self->radius;
        fr.from.z = POS(self)->z + 40.0f;
        speed = force * 3.0f + 121.0f;
    }
    {
        char *o = vptr(self, 42);
        VEnt *e = &((Any *)o)->vt[4];

        o += e->delta;
        silent = ((s32 (*)())e->fn)(o, EffectFrozen_type()) != 0;
    }
    for (i = 0; i < 2; i++) {
        if (i != 0 || !keep) {
            s32 j = 0;

            vset(MODEL(self), 9, 1 << i);
            for (mask = vlong(MODEL(self), 6); mask; mask >>= 1, j++) {
                if ((s32)(mask & 1)) {
                    f32 one = 1.0f;
                    void *mem = FUN_0017b380(0x248);
                    Actor *p;
                    f32 t;
                    s32 yaw;
                    void *m;

                    fr.a.v = *POS(self);
                    yaw = vint(self, 3);
                    m = vptr(MODEL(self), 2);
#ifdef __mips__
                    p = PhProp_construct_0029e3b0(mem, &fr.a.v, yaw, m, vptr(MODEL(self), 4), (s64)1 << j, 0x832E, 0, one);
#else
                    p = PhProp_construct_0029e3b0(mem, &fr.a.v, yaw, m, vptr(MODEL(self), 4), (s64)1 << j, 0x832E, one, 0);
#endif
                    FUN_00188fd0(p, actor_get_flags(p) & (s32)0xFFFDFDFF);
                    t = vflt(vptr(self, 42), 13);
                    if (silent)
                        t = one;
                    p->dt = t;
                    if (hitter && !dcast(hitter)) {
                        fr.a.v = *POS(p);
                        v3_sub(&fr.push, &fr.a.v, &fr.from);
                        v3_mul(&fr.push, one / v3_len(&fr.push));
                        v3_mul(&fr.push, speed);
                        p->fF4 = fr.push.x + (rndf() - 0.5f) * 0.125f * 313.0f;
                        p->fF8 = fr.push.y + (rndf() - 0.5f) * 0.125f * 313.0f;
                    } else {
                        p->fF4 = (rndf() - 0.5f) * 313.0f;
                        p->fF8 = (rndf() - 0.5f) * 313.0f;
                    }
                    FUN_0029e7b0(p, 0x832E);
                }
            }
        }
    }
    if (self->fCC) {
        s32 j = 0;
        f32 (*mtx)[3];

        vset(MODEL(self), 9, 4);
        m_clear(fr.c.m);
        mtx = fr.c.m;
        fr.a.v = *POS(self);
        FUN_00143018(mtx, &fr.a.v, vint(self, 3));
        for (mask = vlong(MODEL(self), 6); mask; mask >>= 1, j++) {
            if ((s32)(mask & 1)) {
                void *mem = FUN_0017b380(0x190);
                Actor *p;
                void *m;

                fr.a.v = *POS(self);
                m = vptr(MODEL(self), 2);
                p = Prop_construct_0029c728(mem, &fr.a.v, m, vptr(MODEL(self), 4), (s64)1 << j, 0, mtx);
                p->radius = vflt(self, 5);
            }
        }
    }
    if (keep)
        vset(MODEL(self), 9, 1);
    {
        s32 n = find(&fr.a.k, &fr.b.k, &fr.c.k, D_003E6730, self->surface, D_003F9A30);
        void *h;

        lib_sprintf(fr.name, D_003E6740, n, vint(self, 13));
        h = lump_get_entry(D_003F9A38, fr.name, 1);
        fr.a.v = *POS(self);
        FUN_001a4640(h, &fr.a.v, 1.0f);
    }
}
