/* Contato entre duas entidades: sobe em cima, arremessa ou empurra, conforme flags e altura. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Ent {
    char *vt;       /* 0x00 */
    char p4[8];
    f32 height;     /* 0x0C */
} Ent;

#define VENT(o, off) ((struct VE *)((o)->vt + (off)))
typedef V3 *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV1)(void *, V3 *);
static inline V3 *GETPOS(Ent *o) { struct VE *e = VENT(o, 8); return ((PFP)e->f)((char *)o + e->d); }
static inline void SETPOS(Ent *o, V3 *p) { struct VE *e = VENT(o, 16); ((PFV1)e->f)((char *)o + e->d, p); }
static inline f32 RADIUS(Ent *o) { struct VE *e = VENT(o, 40); return ((PFF)e->f)((char *)o + e->d); }

extern s64 actor_get_flags(void *);
extern s32 FUN_00186828(Ent *, V3 *, s32, s32, s32, s32);
extern s32 FUN_00188228(V3 *, V3 *, s32, s32, s32, f32);
extern f32 world_ground_height(s32, V3 *, f32);
extern s32 D_003F7368;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, const V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

s32 FUN_00185e30(Ent *self, Ent *other, V3 *dir, f32 *top, s32 force) {
    V3 d;
    V3 pos;
    V3 cur;
    s32 res;
    f32 h;
    f32 ground;

    if ((actor_get_flags(other) | actor_get_flags(self)) & 0x400) {
        h = GETPOS(self)->z;
        h += self->height;
        if (h < GETPOS(other)->z + 3.0f)
            return 0;
        h = GETPOS(other)->z + other->height;
        if (h < GETPOS(self)->z - 5.0f)
            return 0;
        if ((dir->x * dir->x + dir->y * dir->y > 0.001f && h - GETPOS(self)->z < 5.0f) || force) {
            if (*top < h)
                *top = h;
            return 6;
        }
    }
    if ((actor_get_flags(other) & ((s64)0x8000 << 17)) && !(actor_get_flags(other) & 0x1000)) {
        if (!(actor_get_flags(self) & 0x800)) {
            v3_set(&d, -dir->x, -dir->y, 0.0f);
            pos = *GETPOS(other);
            v3_scale(&cur, &d, 60.0f);
            res = FUN_00186828(other, &cur, 0, 0, 0, 0);
            if (!(actor_get_flags(other) & ((s64)0x8000 << 25))) {
                cur = *GETPOS(other);
                ground = world_ground_height(D_003F7368, &cur, RADIUS(other));
                if ((res & 3) || ground - pos.z > 2.0f) {
                    SETPOS(other, &pos);
                    v3_set(&cur, dir->x, dir->y, 0.0f);
                    pos = *GETPOS(self);
                    FUN_00188228(&pos, &cur, 1, 0, 0, RADIUS(self));
                    SETPOS(self, &pos);
                } else {
                    pos = *GETPOS(other);
                    pos.z = ground;
                    SETPOS(other, &pos);
                }
            }
            return 2;
        }
        if (actor_get_flags(self) & 0x1000)
            goto zero;
    }
    v3_set(&d, dir->x, dir->y, 0.0f);
    pos = *GETPOS(self);
    FUN_00188228(&pos, &d, 1, 0, 0, RADIUS(self));
    SETPOS(self, &pos);
    return 2;
zero:
    return 0;
}
