/* FUN_00301860: atualizacao do ataque: vira para o alvo e, quando o som do golpe acaba,
 * aplica o dano se o alvo estiver perto e passa para o proximo golpe. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Self {
    s32 until;              /* 0x00 */
    Handle target;          /* 0x04 */
    s32 x8;
    void *key;              /* 0x0C */
    s32 voice;              /* 0x10 */
    s32 n;                  /* 0x14 */
} Self;

typedef Obj *(*ObjFn)(void *);
typedef V3 *(*PosFn)(void *);

extern void FUN_00301ac0(Self *self, Obj *actor);
extern Obj *handle_target(Handle *h);
extern void FUN_002fabc8(Obj *actor, V3 *dir, f32 t);
extern s32 FUN_00108860(void *o, void *key, s32 voice, s32 a3);
extern s32 FUN_00108660(void *key, s32 a1, f32 t);
extern s32 FUN_00163408(f32 lo, f32 hi, Obj *a, Obj *b, u32 flags, s32 unused, f32 *outAmt, s32 *outX, V3 *pdir);
extern f32 D_003E9A28[];
extern s32 D_003F736C;

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V3 *get_pos(Obj *o) {
    VE *e = VENT(o, 1);
    return ((PosFn)e->f)(THIS(o, e));
}

static inline Obj *get_obj(Obj *o, s32 n) {
    VE *e = VENT(o, n);
    return ((ObjFn)e->f)(THIS(o, e));
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

s32 TheKeyStateAttack_CheapshotAttack_v5(Self *self, Obj *actor) {
    V3 dir;
    Handle *h = &self->target;

    FUN_00301ac0(self, actor);
    v3_set(&dir, 0.0f, 0.0f, 0.0f);
    if (h->p != 0) {
        V3 d;
        V3 *a = get_pos(handle_target(h));

        v3_sub(&d, a, get_pos(actor));
        dir = d;
        FUN_002fabc8(actor, &dir, 0.4f);
    }
    if (self->voice != 0) {
        if (FUN_00108860(get_obj(get_obj(get_obj(actor, 36), 8), 11), self->key, self->voice, 1) == 0) {
            if (h->p != 0 && dir.x * dir.x + dir.y * dir.y < 5250.0f) {
                if (self->n != 3) {
                    Obj *o = handle_target(h);
                    FUN_00163408(50.0f, 50.0f, o, actor, 0x04000001, 0, 0, 0, 0);
                } else {
                    Obj *o = handle_target(h);
                    FUN_00163408(70.0f, 70.0f, o, actor, 0x40000001, 0, 0, 0, 0);
                }
            }
            if (self->n < 3) {
                f32 t = D_003E9A28[self->n];
                self->n++;
                self->voice = FUN_00108660(self->key, 3, t);
            } else {
                self->voice = 0;
            }
        }
    }
    return D_003F736C < self->until;
}
