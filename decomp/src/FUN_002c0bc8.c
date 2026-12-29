/* Le o estado do ator de um buffer e devolve quantos bytes consumiu. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { void *p; } Handle;
typedef struct {
    u8 pad0[0x1C];
    f32 health;
} Stats;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x40 - 4];
    struct {
        u64 lo : 50;
        u64 kind : 6;
        u64 hi : 8;
    } bits;
    u8 pad48[0x58 - 0x48];
    Handle anim;
    u8 pad5C[0x428 - 0x5C];
    Stats stats;
    Handle shadow;
} Self;
typedef struct {
    void *from;
    f32 scale;
    V3 dir;
    s16 x14;
    s32 x18;
} Msg;

extern s32 D_003F7368;

extern Obj *StandardBehavior_v7(Handle *);
extern Obj *StandardBehavior_v8(Handle *);
extern Obj *StandardBehavior_v13(Handle *);
extern void FUN_00258c58(Self *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181e88(Self *);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern void StandardModel_v17(void *, f32);

typedef Obj *(*ObjFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))
#define VENT(o, i) ((char *)(o) + (o)->vt[i].delta)

static inline f32 stat_max(Obj *o)
{
    return VCALL(FltFn, o, 9);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, void *from)
{
    m->from = from;
    m->scale = 1.0f;
    v3_set(&m->dir, 0.0f, 0.0f, 0.0f);
    m->x14 = 0;
    m->x18 = 0;
}

static inline void call_i(Obj *o, s32 i, s32 a)
{
    ((void (*)(void *, s32))o->vt[i].fn)(VENT(o, i), a);
}

static inline void call_pi(Obj *o, s32 i, void *a, s32 b)
{
    ((void (*)(void *, void *, s32))o->vt[i].fn)(VENT(o, i), a, b);
}

static inline void call_p(Obj *o, s32 i, void *a)
{
    ((void (*)(void *, void *))o->vt[i].fn)(VENT(o, i), a);
}

static inline void call_pf(Obj *o, s32 i, void *a, f32 b)
{
    ((void (*)(void *, void *, f32))o->vt[i].fn)(VENT(o, i), a, b);
}

s32 ScriptActor_v27(Self *self, u8 *data)
{
    u8 *start = data;
    Stats *st = &self->stats;
    Obj *o;
    s32 flags;
    union {
        Msg m;
        V3 v;
    } u;

    o = VCALL(ObjFn, self, 39);
    data += 4;
    call_i(o, 9, *(s32 *)(data - 4));
    data += 4;
    st->health = stat_max(VCALL(ObjFn, self, 41)) * *(f32 *)(data - 4);
    data += 4;
    self->bits.kind = *(data - 4);
    data += 4;
    flags = *(s32 *)(data - 4);
    if (flags & 1)
        FUN_00258c58(self);
    else if (flags & 2)
        FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
    if (st->health <= 0.0f) {
        V3 pos;
        void *shadow;

        if (flags & 4) {
            call_pi(StandardBehavior_v7(&self->anim), 6, self, 4);
        } else {
            call_pi(StandardBehavior_v7(&self->anim), 6, self, 0x200);
        }
        shadow = &self->shadow;
        call_pi(StandardBehavior_v7(&self->anim), 5, self, 0x12);
        FUN_00188fd0(self, actor_get_flags(self) | 0x2800200);
        FUN_00181e88(self);
        msg_init(&u.m, self);
        call_p(StandardBehavior_v7(&self->anim), 2, &u.m);
        call_pf(StandardBehavior_v8(&self->anim), 2, &u.m, 1.0f);
        pos = *VCALL(PosFn, self, 1);
        StandardModel_v17(shadow, FUN_001b5610(D_003F7368, &pos, VCALL(FltFn, self, 5)));
    }
    if (flags & 8) {
        data += 4;
        u.v.x = *(f32 *)(data - 4);
        data += 4;
        u.v.y = *(f32 *)(data - 4);
        data += 4;
        u.v.z = *(f32 *)(data - 4);
        ((void (*)(void *, V3 *))self->vt[2].fn)(VENT(self, 2), &u.v);
        call_p(StandardBehavior_v13(&self->anim), 12, &u.v);
    }
    return data - start;
}
