/* FUN_002e9038: arremesso de um chefe: espera, desiste ou repete conforme o alvo, cria o projetil na mao, leva-o
 * junto com a mao e o solta na direcao do alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Obj {
    VE *vt;
    char p4[0x114];
    s32 f118;
} Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Local { Handle h; s32 pad[2]; } Local;     /* espaco do quadro original */
typedef struct Actor { char p0[0x3DC]; s32 f3DC; } Actor;

typedef struct Self {
    VE *vt;
    char p4[0x1C];
    char f20[0x474];
    s32 f494;
    char p498[0x28];
    s32 frame;          /* 0x4C0 */
    char p4C4[0xC];
    s32 tries;          /* 0x4D0 */
    char p4D4[0x30];
    Handle held;        /* 0x504 */
    s32 list;           /* 0x508 */
} Self;

extern f32 D_003FBCC4;
extern char D_006CC508[], D_006CC560[];
extern char D_003E8200[], D_003E8480[], D_003E8498[], D_003E84B0[];

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void list_free_all(void *);
extern s32 FUN_00174bc8(void *, void *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002e77e0(Self *);
extern void FUN_002e7ea0(Self *);
extern f32 FUN_002ca258(Self *);
extern s32 FUN_002ca338(Self *);
extern Actor *FUN_002ca6c8(Self *);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002cbff8(Self *);
extern void FUN_00259790(Self *, s32, V3 *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void *FUN_001846f0(char *, V3 *, s16, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_acc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3_normalize(V3 *v, V3 *ret) { v3_scale(v, inv_sqrt(v3_dot(v, v))); *ret = *v; }

static inline void *vobj(void *o, s32 n)
{
    VE *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->f)((char *)o + e->d);
}
static inline s32 gt(s32 a, s32 b) { return a > b; }
static inline s32 vint(void *o, s32 n)
{
    VE *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}
static inline void hcopy(Handle *h, Handle *o) { h->p = 0; handle_set(h, handle_target(o)); }
static inline Handle *target_of(Self *self) { return vobj(vobj(vobj(vobj(self, 36), 9), 6), 6); }

void FUN_002e9038(Self *self)
{
    Local l;
    V3 pos;
    V3 dir;
    V3 t;
    V3 vel;

    if (++self->frame == 120) {
        hcopy(&l.h, target_of(self));
        if (actor_get_flags(handle_target(&l.h)) & 0x800000) {
            self->f494 = 0;
            FUN_002e77e0(self);
            self->tries = 0;
            list_free_all(&l.h);
            return;
        }
        if (++self->tries == 4) {
            FUN_002e77e0(self);
            self->tries = 0;
            self->f494 = 0;
            list_free_all(&l.h);
            return;
        }
        self->frame = 0;
        if (FUN_002ca258(self) <= D_003FBCC4) {
            FUN_002e7ea0(self);
            self->tries = 0;
            self->f494 = 0;
            list_free_all(&l.h);
            return;
        }
        FUN_002cae10(self, D_003E8480);
        list_free_all(&l.h);
    } else if (self->frame > 121) {
        FUN_002e77e0(self);
        self->tries = 0;
        self->f494 = 0;
        return;
    }

    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&dir, 0.0f, 0.0f, 0.0f);
    FUN_00259790(self, 0, &pos, &dir);
    v3_normalize(&dir, &t);
    if (self->frame == 35) {
        FUN_00155c80(BYREF_ARG(pos), 2.0f, 0, D_006CC508, D_006CC560, 0);
        FUN_001a4640(lump_get_entry(D_003E8200, D_003E8498, 1), &pos, 1.0f);
    }
    if (self->frame == 37) {
        void *o;

        v3_mul(&t, &dir, 10.0f);
        v3_acc(&pos, &t);
        o = FUN_001846f0(D_003E84B0, &pos, vint(self, 3) - 0x3FFF, 0);
        FUN_00188fd0(o, actor_get_flags(o) | ((s64)0x8100 << 28));
        handle_set(&self->held, o);
        FUN_00174bc8(&self->list, self->f20, o);
    }
    if (gt(self->frame, 37) && !gt(self->frame, 77)) {
        v3_mul(&t, &dir, 10.0f);
        v3_acc(&pos, &t);
        {
            Obj *o = handle_target(&self->held);
            VE *e = &o->vt[2];

            ((void (*)(void *, V3 *))e->f)((char *)o + e->d, &pos);
        }
        {
            Obj *o = handle_target(&self->held);
            VE *e = &o->vt[4];

            ((void (*)(void *, s16))e->f)((char *)o + e->d, vint(self, 3) - 0x3FFF);
        }
        if (self->frame == 77) {
            Actor *a;

            hcopy(&l.h, target_of(self));
            v3_sub(&t, vobj(handle_target(&l.h), 1), &pos);
            v3_normalize(&t, &vel);
            v3_set(&vel, 0.0f, 0.0f, 0.0f);
            if (FUN_002ca338(self) >= 10)
                vel = dir;
            else
                vel = t;
            a = FUN_002ca6c8(self);
            if ((actor_get_flags(a) & ((s64)0x8000 << 20)) && a->f3DC) {
                v3_scale(&vel, 2.0f);
                vel.z += 0.5f;
            }
            vel.z += 0.1f;
            v3_scale(&vel, 350.0f);
            {
                Obj *m = vobj(handle_target(&self->held), 35);
                VE *e = &m->vt[6];

                ((void (*)(void *, void *, V3 *))e->f)((char *)m + e->d, handle_target(&self->held), &vel);
            }
            ((Obj *)handle_target(&self->held))->f118 = 1;
            FUN_002cbff8(self);
            list_free_all(&l.h);
        }
    }
}
