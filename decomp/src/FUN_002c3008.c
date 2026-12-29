#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 delta; s16 index; void (*fn)(void); } VEnt;
typedef struct { f32 x, y, z; } V3;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Str16 { s32 data; s32 len; char *vt; s32 tag; } Str16;
typedef struct Str { Str16 s; s16 pad10; s16 flags; } Str;
typedef struct Self {
    VEnt *vt;
    u8 pad4[0x48C - 4];
    V3 home;
    s32 timer;
    s32 pad49C;
    s32 started;
} Self;
typedef struct Slot { Obj *actor; u8 pad4[0xB4]; } Slot;
typedef struct Party { u8 pad0[0x6C]; Slot slots[1]; } Party;

typedef Obj *(*FnObj)(void *);
typedef f32 (*FnGetF)(void *);
typedef void (*FnSetF)(void *, f32);
typedef V3 *(*FnPos)(void *);
typedef s32 (*FnKey)(void *);
typedef void (*FnName)(Str16 *, void *, void *);
typedef Str16 *(*FnStr)(void *);
typedef void (*FnGo)(void *, V3 *);

extern char D_003B57D8[];
extern char D_003E68F0[];
extern char D_003E6908[];
extern Party D_006C2D60;
asm(".extern D_003F85F8, 4");
extern s32 D_003F85F8;

f32 FUN_00166388(void);
void ScriptActor_v23(Self *);
Obj *FUN_0019d8e0(void);
s32 level_script_get(void);
Obj *FUN_00380ef8(s32);
Obj *FUN_0019db60(Obj *, s32);
void ScriptFunction_construct_0019d028(Str *, Str16 *);
void ScriptFunction_destroy(void *, s32);
s32 FUN_002caf98(Self *, char *);
s32 FUN_001ccca8(s32);
s32 actor_get_flags(Obj *);
void FUN_00182c38(V3 *, V3 *, s32, s32, s8 *, s32);
void FUN_0012d858(Self *, s32, s32);
void FUN_002c2718(Self *);

#define VCALL(T, obj, n) ((T)(obj)->vt[n].fn)
#define VTHIS(obj, n) ((void *)((char *)(obj) + (obj)->vt[n].delta))

static inline Obj *self_model(Self *s) {
    VEnt *e = &s->vt[41];
    return ((FnObj)e->fn)((char *)s + e->delta);
}

static inline f32 obj_length(Obj *o) {
    VEnt *e = &o->vt[9];
    return ((FnGetF)e->fn)((char *)o + e->delta);
}

static inline V3 *actor_pos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((FnPos)e->fn)((char *)o + e->delta);
}

static inline V3 *self_pos(Self *s) {
    VEnt *e = &s->vt[1];
    return ((FnPos)e->fn)((char *)s + e->delta);
}

static inline Str16 *self_anim(Self *s) {
    VEnt *e = &s->vt[36];
    Obj *o = ((FnObj)e->fn)((char *)s + e->delta);
    Obj *p;

    e = &o->vt[9];
    p = ((FnObj)e->fn)((char *)o + e->delta);
    e = &p->vt[5];
    return ((FnStr)e->fn)((char *)p + e->delta);
}

static inline s32 str_same(Str16 *a, Str16 *b) {
    s32 r = 0;
    if (a->len == b->len) r = a->data == b->data;
    return r;
}

static inline s32 str_eq(Str16 *a, Str16 *b) {
    s32 r = 0;
    if (str_same(a, b)) r = a->tag == b->tag;
    return r;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline Slot *party_slot(Party *p, s32 i) {
    Slot *t = p->slots;
    return t + i;
}

static inline void str_init(Str *s, Str16 *from) {
    ScriptFunction_construct_0019d028(s, from);
    s->s.vt = D_003B57D8;
    s->s.tag = 0;
    s->flags = 0;
}

static inline void str_end(Str *s) {
    s->s.vt = D_003B57D8;
    ScriptFunction_destroy(s, 2);
}

/* Parado perto da origem tempo demais: vai ate um heroi (nomes hipoteticos). */
void Superbot_v23(Self *self) {
    V3 pos;
    Str anim;
    union { Str16 name; V3 to; } u;
    s8 found[16];

    if (!self->started) {
        {
            Obj *m = self_model(self);
            VEnt *e = &m->vt[8];
            char *p = (char *)m + e->delta;
            ((FnSetF)e->fn)(p, obj_length(self_model(self)) / FUN_00166388());
        }
        {
            Obj *m = self_model(self);
            VEnt *e = &m->vt[10];
            char *p = (char *)m + e->delta;
            ((FnSetF)e->fn)(p, obj_length(self_model(self)));
        }
        self->started = 1;
    }
    ScriptActor_v23(self);
    pos = *self_pos(self);
    {
        Str16 *un = &u.name;
        Obj *table = FUN_0019d8e0();
        Obj *lang = FUN_00380ef8(level_script_get());
        VEnt *e = &lang->vt[6];
        Obj *rec = FUN_0019db60(table, ((FnKey)e->fn)((char *)lang + e->delta));
        e = &rec->vt[1];
        ((FnName)e->fn)(un, (char *)rec + e->delta, D_003E68F0);
        str_init(&anim, &u.name);
        ScriptFunction_destroy(&u.name, 2);
    }
    if (str_eq(self_anim(self), &anim.s)
        && FUN_002caf98(self, D_003E6908)
        && (v3_sub(&u.to, &self->home, &pos), u.to.x * u.to.x + u.to.y * u.to.y < 5.0f)) {
        self->timer++;
    } else {
        self->timer = 0;
    }
    if (self->timer > 240) {
        s32 i;
        for (i = 0; i < D_003F85F8; i++) {
            Slot *s = party_slot(&D_006C2D60, i);
            if (s->actor && !FUN_001ccca8(i) && !(actor_get_flags(s->actor) & 0x800000)) {
                V3 at;
                VEnt *e;

                at = *actor_pos(s->actor);
                FUN_00182c38(&u.to, &at, 0x3C, 0x14, found, 0);
                if (!found[0]) u.to = *actor_pos(s->actor);
                FUN_0012d858(self, 0x3C, 1);
                e = &self->vt[2];
                ((FnGo)e->fn)((char *)self + e->delta, &u.to);
                break;
            }
        }
    }
    self->home = pos;
    FUN_002c2718(self);
    str_end(&anim);
}
