/* FUN_002df1a8: gerador periodico: a cada 60 quadros cria um inimigo num ponto sorteado ao redor,
 * ate o limite de vivos. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    struct VE *vt;          /* 0x000 */
    char p4[0x4B4];
    s32 timer;              /* 0x4B8 */
    char p4BC[0x10];
    s32 left;               /* 0x4CC */
    char *type;             /* 0x4D0 */
} Obj;

typedef struct Thing {
    struct VE *vt;
} Thing;

typedef V3 *(*PosFn)(void *);
typedef Thing *(*ObjFn)(void *);
typedef void (*AddFn)(void *, Thing *, s32);

extern u32 FUN_00188c60(void *o);
extern f32 FUN_00142c98(s16 ang);
extern f32 FUN_00142d50(s16 ang);
extern f32 FUN_001b5610(s32 world, V3 *pos, f32 radius);
extern s32 lib_strcasecmp(char *a, char *b);
extern void FUN_00184458(char *type, Thing **out, s32 max);
extern Thing *FUN_001846f0(char *type, V3 *pos, s32 a2, s32 a3);
extern s64 actor_get_flags(Thing *o);
extern void FUN_00188fd0(Thing *o, s64 flags);
extern s32 D_003F7368;
extern char D_003E7B48[];
extern char D_003E7A58[];

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V3 *pos_of(Obj *o) {
    struct VE *e = VENT(o, 1);
    return ((PosFn)e->f)(THIS(o, e));
}

static inline s32 count(Thing **list) {
    s32 n;
    for (n = 0; list[n] != 0; n++)
        ;
    return n;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_002df1a8(Obj *self) {
    V3 p;
    f32 r, x, y, z, h;
    s16 ang;

    if (self->left > 0 && ++self->timer >= 60) {
        r = 72.0f;
        ang = FUN_00188c60(self);
        z = 360.0f;
        x = pos_of(self)->x + FUN_00142c98(ang) * r;
        y = pos_of(self)->y + FUN_00142d50(ang) * r;
        v3_set(&p, x, y, z);
        h = FUN_001b5610(D_003F7368, &p, 22.0f);
        if (-20.0f < h && h < 1.0f) {
            Thing *list[32];
            s32 n;
            s32 max;

            self->timer = 0;
            self->left--;
            max = 2;
            if (lib_strcasecmp(self->type, D_003E7B48))
                max = 5;
            FUN_00184458(self->type, list, 32);
            n = count(list);
            if (n < max) {
                V3 q;
                Thing *o;

                v3_set(&q, x, y, z);
                o = FUN_001846f0(self->type, &q, 0, 0);
                FUN_00188fd0(o, actor_get_flags(o) | ((s64)0x8000 << 28));
                if (!lib_strcasecmp(self->type, D_003E7A58)) {
                    struct VE *e = VENT(o, 36);
                    Thing *w = ((ObjFn)e->f)(THIS(o, e));
                    Thing *g;

                    e = VENT(w, 7);
                    g = ((ObjFn)e->f)(THIS(w, e));
                    e = VENT(g, 6);
                    ((AddFn)e->f)(THIS(g, e), o, 0x40);
                }
            }
        }
    }
}
