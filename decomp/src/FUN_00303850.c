/* FUN_00303850: atualizacao de um ataque: vira para o alvo, aplica o golpe quando o som acaba
 * e agenda o proximo efeito. Nomes sao hipoteses. */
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

extern void FUN_00303b68(Self *self, Obj *actor);
extern Obj *handle_target(Handle *h);
extern void FUN_002fabc8(Obj *actor, V3 *dir, f32 t);
extern s32 FUN_00108860(void *o, void *key, s32 voice, s32 a3);
extern s32 FUN_00163408(f32 lo, f32 hi, Obj *a, Obj *b, u32 flags, s32 unused, f32 *outAmt, s32 *outX, V3 *pdir);
extern void FUN_00186828(Obj *a, V3 *v, Obj *b, s32 c, s32 d, s32 e);
extern void *lump_get_entry(void *pack, void *name, s32 n);
extern void FUN_00106938(void *o, void *snd, s32 flags, f32 a, f32 b);
extern s32 FUN_001085f8(void *snd);
extern char D_003F9D08[];
extern char D_003E98E8[];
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

static inline s32 get_id(Obj *o) {
    VE *e = VENT(o, 3);
    return ((s32 (*)(void *))e->f)(THIS(o, e));
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

s32 TheKeyStateAttack_ClawAttack_v5(Self *self, Obj *actor) {
    V3 dir;
    V3 p;
    Handle *h = &self->target;

    FUN_00303b68(self, actor);
    v3_set(&dir, 0.0f, 0.0f, 0.0f);
    if (h->p != 0) {
        V3 *a = get_pos(handle_target(h));

        v3_sub(&p, a, get_pos(actor));
        dir = p;
        FUN_002fabc8(actor, &dir, 0.4f);
    }
    if (self->voice != 0) {
        if (FUN_00108860(get_obj(get_obj(get_obj(actor, 36), 8), 11), self->key, self->voice, 1) == 0) {
            if (h->p != 0 && dir.x * dir.x + dir.y * dir.y < 5250.0f) {
                Obj *o = handle_target(h);
                FUN_00163408(70.0f, 70.0f, o, actor, 0x40000001, 0, 0, 0, 0);
                self->n = 1;
            }
            self->voice = 0;
        }
    }
    {
        Obj *r;
        VE *e;

        p = ((V3 (*)(void *, s32))(e = VENT((r = get_obj(get_obj(actor, 36), 8)), 8))->f)(THIS(r, e), get_id(actor));
        FUN_00186828(actor, &p, actor, 0, 0, 0);
    }
    if (D_003F736C < self->until)
        return 1;
    if (self->n != 0) {
        void *snd;

        self->n = 0;
        snd = lump_get_entry(D_003F9D08, D_003E98E8, 1);
        FUN_00106938(get_obj(get_obj(get_obj(actor, 36), 8), 11), snd, 0x800, 0.2f, 0.2f);
        self->until = D_003F736C + FUN_001085f8(snd);
        return 1;
    }
    return 0;
}
