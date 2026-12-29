/* FUN_002a5670: a cada 120 quadros aplica efeito nos objetos próximos do lado certo (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char *vt;
    s16 h4;
    char pad6[0x26];
    char *name;         /* 0x2C */
} Obj;

extern s32 D_003F736C;
extern char D_003E56B0[];

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s32 lib_strcasecmp(char *, char *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00163408(f32, f32, Obj *, Obj *, u32, s32, f32 *, s32 *, V3 *);

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x - b->x, a->y - b->y, a->z - b->z);
}

void FUN_002a5670(Obj *self)
{
    if (D_003F736C % 120 == 0) {
        s64 mask = ((s64)0xA002 << 22) | 0x200;
        V3 lo, hi, r;
        Obj *list[32];
        s32 i;

        FUN_00181bb8(&mask);
        {
            V3 *pos = vpos(self);

            v3_set(&hi, 500.0f, 500.0f, 500.0f);
            v3_sub(&lo, pos, &hi);
        }
        {
            V3 *pos = vpos(self);

            v3_set(&r, 500.0f, 500.0f, 500.0f);
            v3_add(&hi, pos, &r);
        }
        FUN_00182890(&lo, &hi, list, 0x20);
        FUN_00181bd0();
        for (i = 0; list[i]; i++) {
            Obj *o = list[i];

            if (o != self && !lib_strcasecmp(o->name, D_003E56B0)) {
                f32 x = FUN_00142c98(self->h4);
                f32 y = FUN_00142d50(self->h4);

                v3_set(&r, x, y, 0.0f);
                if (r.z < r.x) {
                    V3 *a = vpos(o);
                    V3 *b = vpos(self);

                    if (a->x < b->x)
                        FUN_00163408(5000.0f, 5000.0f, o, self, 0x20, 0, 0, 0, 0);
                } else {
                    V3 *a = vpos(o);
                    V3 *b = vpos(self);

                    if (a->x > b->x)
                        FUN_00163408(5000.0f, 5000.0f, o, self, 0x20, 0, 0, 0, 0);
                }
            }
        }
    }
}
