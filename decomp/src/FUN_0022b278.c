/* SpellWhirlwind: raios entre o dono e ate dois alvos, com luzes em volta (nivel 4 ou mais). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

extern s32 D_003F7F60;
extern s32 D_003FAC0C;
extern void *lib_memset(void *, s32, s32);
extern Obj *handle_target(Handle *);
extern s32 FUN_0022bf70(Whirl *, Obj *);
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);

static inline s32 level(s32 r)
{
    s32 v = r;

    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        v = D_003F7F60;
    return v;
}

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *r, V3 *a, f32 k) { vset(r, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *r, V3 *a, V3 *b) { vset(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *r, V3 *a, V3 *b) { vset(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void vscale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void vinc(V3 *v, V3 *b) { v->x += b->x; v->y += b->y; v->z += b->z; }
static inline void vdec(V3 *v, V3 *b) { v->x -= b->x; v->y -= b->y; v->z -= b->z; }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline u32 irand(Whirl *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 frand(Whirl *s) { return (f32)(s32)irand(s) * 0.000015258789f; }
static inline void vrand(V3 *v, Whirl *s)
{
    v->x = 2.0f * frand(s) - 1.0f;
    v->y = 2.0f * frand(s) - 1.0f;
    v->z = 2.0f * frand(s) - 1.0f;
}
static inline void vball(V3 *out, V3 *v, Whirl *s)
{
    vset(v, 0.0f, 0.0f, 0.0f);
    do {
        vrand(v, s);
    } while (vdot(v, v) > 1.0f);
    *out = *v;
}

static inline s32 hval(Handle *h) { return h->p != 0; }
static inline s32 is_on(Whirl *s) { return s->state == 1; }

void FUN_0022b278(Whirl *self, s32 alpha)
{
    s32 lv = level(self->level);

    if (lv >= 4 && is_on(self)) {
        s32 n = lv - 2;
        s32 m = lv * 3 - 3;
        s32 cnt = 0;
        s32 i;
        f32 k;
        V3 a, b;
        V3 *pa;
        s32 j;
        union { V3 v; Obj *o[3]; } u;
        V3 t30, t40, t50, t60, t70;

        a = *v_pos(self->owner);
        vset(&u.v, 0.0f, 0.0f, 160.0f);
        vadd(&b, &a, &u.v);
        lib_memset(u.o, 0, sizeof(u.o));
        for (i = 0; hval(&self->target[i]); i++) {
            Obj *o = handle_target(&self->target[i]);

            if (FUN_0022bf70(self, o)) {
                u.o[cnt++] = o;
                if (cnt >= 2)
                    goto done;
            }
        }
done:
        for (i = 0; i < n; i++) {
            if (u.o[i] != 0) {
                V3 *p;

                alpha = 255;
                p = v_pos(u.o[i]);
                vset(&t40, 0.0f, 0.0f, v_flt(u.o[i], 7) * 0.5f);
                vadd(&t30, p, &t40);
                b = t30;
            }
            FUN_0018ee58(self->beam[i], &a, &b, alpha, 200);
        }
        k = 1.0f;
        if (self->timer < 60 && self->state == 1)
            k = self->timer / 60.0f * 0.75f + 0.25f;
        for (j = 0; j < m; j++) {
            pa = &a;
            vball(&t60, &t70, self);
            vmul(&t50, &t60, 5.0f);
            vadd(&t30, pa, &t50);
            face_sprite_add(&t30, 5.0f, 30000.0f, 20, 20, 60, alpha >> 1, D_003FAC0C, 0, 2);
            a.z += k * 15.0f;
        }
    }
}
