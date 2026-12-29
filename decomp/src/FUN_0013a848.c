/* FUN_0013a848: prende o alvo (efeito do laco) no ator; devolve 1 se o efeito entrou na lista.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { Actor *p; } Handle;
typedef struct ActorRef { Actor *p; } ActorRef;

#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
/* lista de efeitos do ator: busca pelo tipo e inclui */
typedef struct Effect { char p0[8]; VE *vt; s32 fC; } Effect;

extern void *EffectNoLasso_type(void);

static inline Actor *o_fx(Actor *o) { VE *e = VENT(o, 0x150); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }

static inline Effect *fx_find(Actor *l)
{
    VE *e = VENT(l, 0x20);
    char *t = (char *)l + e->d;

    return ((Effect *(*)(void *, void *))e->f)(t, EffectNoLasso_type());
}

extern ActorRef D_003F9A94;

extern Actor *handle_target(Handle *);
extern void handle_set(Handle *, Actor *);
extern void list_free_all(Handle *);
extern void FUN_002eb888(Actor *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Effect *EffectLassoCapture_construct(void *, Actor *, s32, f32, f32, Handle *, s32);
#else
extern Effect *EffectLassoCapture_construct(void *, Actor *, s32, Handle *, s32, f32, f32);
#endif

static inline s32 fx_add(Actor *l, Effect *p)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Effect *))e->f)((char *)l + e->d, p);
}

static inline void h_copy(Handle *h, Handle *src)
{
    h->p = 0;
    handle_set(h, handle_target(src));
}

s32 FUN_0013a848(Actor *self, s32 level, f32 x, f32 y, Handle *h, s32 n)
{
    Actor *t = handle_target(h);
    Effect *p;
    Effect *old;
    s32 r;

    if (t == D_003F9A94.p && t) {
        r = 0;
        if (!t->f4D4)
            FUN_002eb888(t);
        goto end;
    }
    p = 0;
    old = fx_find(o_fx(self));
    if (!old || !old->fC) {
        Handle tmp;

        h_copy(&tmp, h);
#ifdef __mips__
        p = EffectLassoCapture_construct(FUN_0017b380(100), self, level, x, y, &tmp, n);
#else
        p = EffectLassoCapture_construct(FUN_0017b380(100), self, level, &tmp, n, x, y);
#endif
        if (fx_add(o_fx(self), p)) {
            r = 1;
            goto end;
        }
    }
    if (p)
        ((void (*)(void *, s32))VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    r = 0;
end:
    list_free_all(h);
    return r;
}
