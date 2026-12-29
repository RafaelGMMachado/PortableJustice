/* FUN_0028f2f0: aplica o golpe no alvo: dano, som, efeito na origem e, se o alvo for do tipo certo,
 * repassa o no dele para a origem. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9820, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x00 */
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct TmpHandle {
    Handle h;
} __attribute__((aligned(16))) TmpHandle;

typedef struct Fighter {
    VE *vt;
    char p4[0x58];
    Handle h;               /* 0x5C */
} Fighter;

typedef struct Info {
    char p0[8];
    f32 power;
} Info;

typedef struct Obj {
    s32 x0;
    Info *info;             /* 0x04 */
    s32 flags;              /* 0x08 */
    char pC[8];
    f32 time;               /* 0x14 */
} Obj;

typedef V3 *(*PosFn)(void *);
typedef s32 (*IntFn)(void *);

extern s32 FUN_00163408(f32 lo, f32 hi, Actor *a, Actor *b, u32 flags, s32 unused, f32 *amt, s32 *x, V3 *dir);
extern s32 lump_get_entry(char *name, s32 clip, s32 a2);
extern void FUN_001a4640(s32 snd, V3 *pos, f32 vol);
extern void FUN_001ad6f8(V3 *pos, s32 a, s32 b, s32 c, s32 d, u32 flags, f32 power);
extern void *lib_dynamic_cast(void *ti, void (*to)(void), s32 flag, void *obj, void (*from)(void), void *src);
extern void ActorProjectile_type(void);
extern void GameObject_type(void);
extern s64 actor_get_flags(Actor *o);
extern void *handle_target(Handle *h);
extern void handle_set(Handle *h, void *p);
extern void list_free_all(Handle *h);
extern s32 effect_on_fire_add(Actor *self, s32 time, void *target);
extern char D_003E4608[];
extern s32 D_003F9820;

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline void h_set(Handle *h, void *p) {
    handle_set(h, p);
}

static inline void h_copy(Handle *h, Handle *src) {
    h->p = 0;
    h_set(h, handle_target(src));
}

static inline void *h_get(Handle *h) {
    return handle_target(h);
}

static inline void h_free(Handle *h) {
    list_free_all(h);
}

static inline V3 *pos_of(Actor *a) {
    VE *e = VENT(a, 1);
    return ((PosFn)e->f)(THIS(a, e));
}

static inline s32 get_int(Actor *a, s32 n) {
    VE *e = VENT(a, n);
    return ((IntFn)e->f)(THIS(a, e));
}

static inline Fighter *to_fighter(Actor *a) {
    if (a == 0)
        return 0;
    return lib_dynamic_cast(a->vt[0].f, ActorProjectile_type, 1, THIS(a, a->vt), GameObject_type, a);
}

void FireArrowEffect_v6(Obj *self, Actor *tgt, Actor *src, f32 *amt, s32 *out) {
    union {
        V3 pos;
        TmpHandle h1;
    } u;
    Fighter *f;
    V3 *at;
    s32 time;
    s32 snd;

    FUN_00163408(self->info->power, self->info->power, src, tgt,
                 (self->flags & 0x100) ? 0x4000800 : 0x4000000, 0, amt, out, 0);
    snd = lump_get_entry(D_003E4608, D_003F9820, 1);
    u.pos = *pos_of(tgt);
    FUN_001a4640(snd, &u.pos, 1.0f);
    at = pos_of(src);
    FUN_001ad6f8(at, 6, 1, get_int(src, 11), get_int(src, 13), 0, 10.0f);
    f = to_fighter(tgt);
    if (!(actor_get_flags(src) & ((s64)0x8000 << 18))) {
        TmpHandle h2;
        s32 made2 = 0;
        s32 made1;
        void *node;

        time = (s32)(self->time * 60.0f);
        made1 = 0;
        if (f != 0) {
            made1 = 1;
            h_copy(&u.h1.h, &f->h);
            if (u.h1.h.p != 0) {
                made2 = 1;
                h_copy(&h2.h, &f->h);
                node = h_get(&h2.h);
            } else {
                node = 0;
            }
        } else {
            node = 0;
        }
        effect_on_fire_add(src, time, node);
        if (made2)
            h_free(&h2.h);
        if (made1)
            h_free(&u.h1.h);
    }
}
