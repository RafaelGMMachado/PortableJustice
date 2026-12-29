#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

/* Objeto do jogo: vptr em +0 e nome em +0x2C. */
typedef struct {
    /* 0x00 */ VEnt *vt;
    /* 0x04 */ u8 pad04[0x2C - 0x04];
    /* 0x2C */ const char *name;
} VObj;

typedef struct { f32 x, y, z; } V3;

/* Handle de objeto: só o ponteiro. */
typedef struct { void *p; u8 pad04[0x10 - 0x04]; } Handle;

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
/* Referência contada: o alvo é válido se obj != 0. */
typedef struct { u8 pad00[0xC]; void *obj; } RefBody;
typedef struct { RefBody *p; } Ref;

extern VObj *handle_target(Ref *);
extern void debug_print(s32, const char *, ...);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern const char D_003E1DB0[];
extern const char D_003E1DD0[];

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void h_init(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline VObj *vget(VObj *o, s32 n)
{
    return o->vt[n].fn(VTHIS(o, n));
}

static inline s32 get_s32(VObj *o, s32 n)
{
    return ((s32 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline Ref *get_ref(VObj *o, s32 n)
{
    return ((Ref *(*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline s32 ref_ok(Ref *r)
{
    s32 ok = 0;

    if (r->p != 0) {
        ok = r->p->obj != 0;
    }
    return ok;
}

static inline V3 *get_pos(VObj *o)
{
    return ((V3 *(*)(void *))o->vt[1].fn)(VTHIS(o, 1));
}

static inline f32 get_f32(VObj *o, s32 n)
{
    return ((f32 (*)(void *))o->vt[n].fn)(VTHIS(o, n));
}

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline f32 v3_len(V3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v3_set(v, v->x * s, v->y * s, v->z * s);
}

/* Comando de script: empurra o alvo do componente 37 na direção do alvo do componente 36 (ou para a frente). */
s32 FUN_0025f468(void *amx, s32 *args)
{
    Handle h;

    h_init(&h, args[1]);
    debug_print((s32)0x80000000, D_003E1DB0);
    if (h.p != 0) {
        if (ref_ok(get_ref(vget(FUN_00393d48(&h), 37), 3))) {
            Ref *tgt = get_ref(vget(vget(vget(FUN_00393d48(&h), 36), 9), 6), 6);
            V3 dir;

            v3_set(&dir, 0.0f, 0.0f, 0.0f);
            if (ref_ok(tgt)) {
                V3 a = *get_pos(FUN_00393d48(&h));
                V3 b = *get_pos(handle_target(tgt));
                V3 d;

                b.z += get_f32(handle_target(tgt), 7) * 0.5f;
                v3_set(&d, b.x - a.x, b.y - a.y, b.z - a.z);
                dir = d;
            } else {
                V3 t;
                f32 s = FUN_00142c98(get_s32(FUN_00393d48(&h), 3));

                v3_set(&t, s, FUN_00142d50(get_s32(FUN_00393d48(&h), 3)), 0.3f);
                dir = t;
            }
            v3_scale(&dir, 1.0f / v3_len(&dir));
            v3_scale(&dir, 450.0f);
            {
                VObj *o = vget(handle_target(get_ref(vget(FUN_00393d48(&h), 37), 3)), 35);
                VEnt *e = &o->vt[6];
                void *self = (char *)o + e->delta;

                e->fn(self, handle_target(get_ref(vget(FUN_00393d48(&h), 37), 3)), &dir);
            }
            {
                VObj *o = vget(FUN_00393d48(&h), 37);
                VEnt *e = &o->vt[5];
                void *self = (char *)o + e->delta;

                e->fn(self, FUN_00393d48(&h));
            }
        } else {
            debug_print(4, D_003E1DD0, FUN_00393d48(&h)->name);
        }
    }
    return 1;
}
