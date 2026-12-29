#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    void *res;
    s32 b;
    f32 f8;
    s32 pad0;
    f32 f10;
    char pad1[8];
    s16 flags;
    s16 pad2;
} Key;

typedef struct {
    s32 f0;
    u8 count;
    u8 f5;
    Key keys[1];
} Track;

typedef struct {
    void *vt;
    char p0[0x54];
    s32 f58;
    char p1[4];
    char ref[0x30];
    Track track;
    V3 dir;
    s32 fC4;
    char *name;
} Obj;

extern void GameObject_construct_00188550(Obj *, char *, BYREF(V3), s32);
extern void StandardModel_construct_002bf378(void *);
extern void *lump_get_entry(void *, char *, s32);
extern void StandardModel_v3(void *, void *);
extern void StandardModel_v5(void *, void *);
extern void GameObject_v16(Obj *, f32);
extern void FUN_00106570(Track *);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void *StandardModel_v2(void *);
extern void FUN_00187bd8(Obj *, void *);
extern f32 lib_acosf(f32);
extern void GameObject_v4(Obj *, s16);
extern void FUN_00181ce8(Obj *);

extern char D_003F8AA0[];
extern char D_003B8D38[];

static inline void key_init(Key *k) {
    k->res = 0;
    k->b = 0;
    k->flags = 0;
}

static inline void track_init(Track *t) {
    Key *k;
    s32 n;

    t->f0 = 0;
    k = t->keys;
    n = 0;
    do {
        key_init(k);
        k++;
        n--;
    } while (n != -1);
    t->f5 = 1;
}

static inline f32 clampf(f32 x, f32 lo, f32 hi) {
    if (x > hi)
        x = hi;
    else if (x < lo)
        x = lo;
    return x;
}

Obj *Power_Flyer_construct(Obj *self, BYREF_PARAM(V3, pos), f32 scale, V3 *dir, char *name, char *anim, void *cfg,
                  char *anim2, void *alt, s32 owner) { BYREF_LOCAL(V3, pos)
    Track *t = &self->track;
    f32 a;

    GameObject_construct_00188550(self, D_003F8AA0, BYREF_ARG(pos), 0);
    self->f58 = owner;
    self->vt = D_003B8D38;
    StandardModel_construct_002bf378(self->ref);
    track_init(t);
    self->dir = *dir;
    self->fC4 = -1;
    self->name = *(char **)&name;
    StandardModel_v3(self->ref, lump_get_entry(cfg, anim, 1));
    StandardModel_v5(self->ref, lump_get_entry(alt ? alt : cfg, anim2, 1));
    GameObject_v16(self, scale);
    {
        void *res = lump_get_entry(cfg, self->name, 1);

        FUN_00106570(t);
        self->track.count = 1;
        self->track.keys[0].res = res;
        self->track.keys[0].f8 = 1.0f;
        self->track.keys[0].f10 = 1.0f;
        self->track.keys[0].flags = 0x1A05;
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    FUN_00187bd8(self, StandardModel_v2(self->ref));
    a = lib_acosf(clampf(self->dir.x, -1.0f, 1.0f));
    if (self->dir.y < 0.0f)
        a = 6.2831853f - a;
    GameObject_v4(self, (s16)(a * 10430.378f));
    FUN_00181ce8(self);
    return self;
}
