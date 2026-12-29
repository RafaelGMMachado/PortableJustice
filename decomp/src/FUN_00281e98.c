#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFF)(void *, f32);
typedef void (*PFV)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct VT0 { s16 off; s16 idx; void *(*ti)(void); } VT0;

typedef struct Tgt {
    char pad[0xC8];
    s32 fC8;
} Tgt;

typedef struct Self {
    char pad0[0xC];
    f32 f0C;
    char *vt;               /* 0x10 */
} Self;

typedef struct Obj { char *vt; } Obj;

extern char D_003BF568[];
extern char D_003E4518[];
extern char D_003E4528[];
extern char D_003E4538[];

/* a base guarda o 2º argumento em 0x0 e usa o 3º; os dois são só repassados */
void ProjectileEffect_construct(Self *self, Obj *o, void *key);
void *lump_get_entry(char *a, char *b, s32 c);
void *lib_dynamic_cast(void *(*ti)(void), void (*to)(void), s32 flag, void *obj, void (*from)(void), void *src);
void ActorProjectile_type(void);
void GameObject_type(void);

static inline void *dcast(Obj *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return lib_dynamic_cast(vt->ti, ActorProjectile_type, 1, (char *)p + vt->off, GameObject_type, p);
}

static inline void *get_sub(Obj *o)
{
    VE *e = VENT(o, 0x138);
    return e->f((char *)o + e->d);
}

static inline void sub_call(Obj *o, s32 off, void *arg)
{
    void *s = get_sub(o);
    VE *e = VENT(s, off);
    ((PFV)e->f)((char *)s + e->d, arg);
}

static inline void set_scale(Obj *o, f32 v)
{
    VE *e = VENT(o, 0x80);
    ((PFF)e->f)((char *)o + e->d, v);
}

Self *WatchTowerMissile_construct(Self *self, Obj *o, void *key)
{
    void *a;
    void *b;

    ProjectileEffect_construct(self, o, key);
    self->vt = D_003BF568;
    a = lump_get_entry(D_003E4518, D_003E4528, 1);
    b = lump_get_entry(D_003E4518, D_003E4538, 1);
    self->f0C = 0.5f;
    if (o) {
        sub_call(o, 0x18, a);
        sub_call(o, 0x28, b);
        set_scale(o, 1.5f);
        ((Tgt *)dcast(o))->fC8 = 1;
    }
    return self;
}
