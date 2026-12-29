/* Hypothesis: FUN_002fc018(self, other) asks whether other is behind self: the dot product of
   (other position - self position) with a direction taken from a self sub-object is negative.
   State 0 (low 2 bits of the flags at +0x290) returns 1 when FUN_00378d18(other name, str) is 0. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 delta;
    s16 pad;
    void *(*method)(void *);
} VEntry;

typedef struct VObject {
    VEntry *vtable;
} VObject;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef void (*GetV3)(V3 *, void *);

typedef struct Self {
    VEntry *vtable;
    char pad4[0x290 - 4];
    u64 flags;
} Self;

typedef struct Other {
    VEntry *vtable;
    char pad4[0x2C - 4];
    char *name;
} Other;

extern s32 lib_strcasecmp(const char *, const char *);
extern const char D_003E9358[];

static inline void *vcall(void *object, s32 slot)
{
    VEntry *entry = &((VObject *)object)->vtable[slot];

    return entry->method((char *)object + entry->delta);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 boss_TheKeyGrenade_v25(Self *self, Other *other)
{
    if ((self->flags & 3) == 0 && lib_strcasecmp(other->name, D_003E9358) == 0) {
        return 1;
    }
    if ((self->flags & 3) == 2) {
        if (vcall(vcall(self, 38), 9) != 0) {
            V3 d;
            V3 n;
            V3 *there = vcall(other, 1);
            V3 *here = vcall(self, 1);
            void *o;
            VEntry *e;
            V3 *r;

            v3_sub(&d, there, here);
            r = &n;
            o = vcall(self, 35);
            e = &((VObject *)o)->vtable[5];
            ((GetV3)e->method)(r, (char *)o + e->delta);
            if (v3_dot(&d, &n) < 0.0f) {
                return 1;
            }
        }
    }
    return 0;
}
