/* FUN_001b40b0: conta (e avisa) os atores dentro de uma caixa em volta do objeto (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Self {
    VE *vt;
    char pad4[0x54];
    f32 f58;
    s32 f5C;
} Self;

typedef V3 *(*PosFn)(void *);
typedef void (*SendFn)(void *, void *);

extern char D_003D58F8[];
extern char D_003F8520[];
extern Obj *D_003F7D94;

extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern char *FUN_001889d8(void *, char *, s32);
extern s64 actor_get_flags(Obj *);
extern s32 lib_strcasecmp(char *, char *);
extern void *level_script_get(void);
extern Obj *FUN_00380ef8(void *);

static inline V3 *self_pos(Self *s)
{
    return ((PosFn)s->vt[1].fn)((char *)s + s->vt[1].delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_001b40b0(Self *self, void *msg)
{
    Obj *list[0x80];
    V3 min;
    s32 pad;
    V3 max;
    char *name;
    s32 i;

    self->f5C = 0;
    v3_set(&min, self_pos(self)->x - self->f58, self_pos(self)->y - self->f58, self_pos(self)->z - self->f58);
    v3_set(&max, self_pos(self)->x + self->f58, self_pos(self)->y + self->f58, self_pos(self)->z + self->f58);
    FUN_00182890(&min, &max, list, 0x80);
    name = FUN_001889d8(self, D_003D58F8, 0);
    for (i = 0; list[i]; i++) {
        if (actor_get_flags(list[i]) & 0x200000000)
            continue;
        if (actor_get_flags(list[i]) & 0x800000)
            continue;
        if (actor_get_flags(list[i]) & 0x100000)
            continue;
        if (name) {
            char *other = FUN_001889d8(list[i], D_003F8520, 0);

            if (!other || lib_strcasecmp(name, other))
                continue;
        }
        self->f5C++;
        if (msg) {
            Obj *o;

            D_003F7D94 = list[i];
            o = FUN_00380ef8(level_script_get());
            ((SendFn)o->vt[4].fn)((char *)o + o->vt[4].delta, msg);
            D_003F7D94 = 0;
        }
    }
}
