#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFV)();
typedef u32 (*PFU)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct { f32 x, y, z; } V3;

typedef struct VT0 { s16 off; s16 idx; void *(*ti)(void); } VT0;

typedef struct Obj { char *vt; } Obj;

typedef struct Actor {
    char *vt;               /* 0x000 */
    char pad4[0x364];
    s32 id;                 /* 0x368 */
} Actor;

typedef struct Self {
    char *vt;
    char pad4[0xA0];
    s32 fA4;
} Self;

extern char D_003F9788[];
extern char D_003E40A8[];

void *lib_dynamic_cast(void *(*ti)(void), void (*to)(void), s32 flag, void *obj, void (*from)(void), void *src);
void Player_type(void);
void GameObject_type(void);
void FUN_001c4be0(s32 id, s32 a);
void *lump_get_entry(char *a, char *b, s32 c);
void FUN_001a4640(void *mgr, V3 *pos, f32 vol);

static inline void *dcast(Obj *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return lib_dynamic_cast(vt->ti, Player_type, 1, (char *)p + vt->off, GameObject_type, p);
}

static inline void *get_sub(Actor *o)
{
    VE *e = VENT(o, 0x138);
    return e->f((char *)o + e->d);
}

static inline u32 get_color(Actor *o)
{
    void *s = get_sub(o);
    VE *e = VENT(s, 0x60);
    return ((PFU)e->f)((char *)s + e->d);
}

static inline void set_alpha(Actor *o, s32 a)
{
    void *s = get_sub(o);
    VE *e = VENT(s, 0x68);
    ((PFV)e->f)((char *)s + e->d, (a << 24) | 0x32C832);
}

static inline V3 *get_pos(Self *o)
{
    VE *e = VENT(o, 0x8);
    return (V3 *)e->f((char *)o + e->d);
}

static inline s32 imin(s32 a, s32 b)
{
    return a < b ? a : b;
}

void FUN_00279b78(Self *self, Obj *o)
{
    Actor *a = (Actor *)dcast(o);
    s32 alpha;
    void *m;

    if (!a)
        return;
    FUN_001c4be0(a->id, self->fA4);
    alpha = (get_color(a) >> 24) + 0xC;
    if (alpha > 0x40)
        alpha = 0x40;
    alpha = (s32)((f32)alpha * 0.75f);
    set_alpha(a, alpha);
    m = lump_get_entry(D_003F9788, D_003E40A8, 1);
    {
        V3 tmp = *get_pos(self);
        FUN_001a4640(m, &tmp, 1.0f);
    }
}
