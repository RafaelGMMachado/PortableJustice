#include "../include/function_names.h"
#include "../include/ee_abi.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
typedef struct { f32 x, y, z; } V3;
#ifdef __mips__
typedef void (*PFP)(void *, f32, s32, V3 *, void *);
#define STUN(f, self, pos, a) ((PFP)(f))(self, 0.0f, 3, pos, a)
#else  /* no console, a ordem entre inteiros e floats não importa */
typedef void (*PFP)(void *, s32, V3 *, void *, f32);
#define STUN(f, self, pos, a) ((PFP)(f))(self, 3, pos, a, 0.0f)
#endif
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Obj {
    char *vt;
} Obj;

typedef struct Holder {
    char pad[0xC];
    Obj *obj;
} Holder;

typedef struct Actor {
    char *vt;
    char pad4[0x1B0];
    Holder *f1B4;           /* 0x1B4 */
    char pad1B8[0x1B0];
    s32 type;               /* 0x368 */
    char pad36C[0x70];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct { s32 kind; char pad[0xB4]; } Entry;
extern Entry D_006C2D60[];

void *Power_EffectShapeShift_type(void);
f32 FUN_001cc7b0(Actor *a);
#ifdef __mips__
void FUN_001c9ed0(Actor *a, s32 b, f32 x, f32 y, f32 z, s64 flags, s32 d);
#else
void FUN_001c9ed0(Actor *a, s32 b, TargetMask flags, s32 d, f32 x, f32 y, f32 z);
#endif

static inline void *get_list(Actor *a)
{
    VE *e = VENT(a, 0x150);
    return e->f((char *)a + e->d);
}

static inline s32 has_item(Actor *a)
{
    void *obj = get_list(a);
    VE *e = VENT(obj, 0x20);
    char *self = (char *)obj + e->d;
    return ((PFI)e->f)(self, Power_EffectShapeShift_type());
}

static inline V3 *get_pos(Actor *a)
{
    VE *e = VENT(a, 0x8);
    return (V3 *)e->f((char *)a + e->d);
}

void FUN_001ca228(Actor *a, f32 t)
{
    f32 range = 80.0f;

    if (D_006C2D60[a->type].kind == 1) {
        if (has_item(a))
            range = 150.0f;
    }
#ifdef __mips__
    FUN_001c9ed0(a, a->f3DC, 0.0f, FUN_001cc7b0(a) + t, range, (s64)0xB000 << 21, 0);
#else
    FUN_001c9ed0(a, a->f3DC, (s64)0xB000 << 21, 0, 0.0f, FUN_001cc7b0(a) + t, range);
#endif
    if (a->f1B4 != 0) {
        Obj *o = a->f1B4->obj;
        VE *e = VENT(o, 0xF8);
        char *self = (char *)o + e->d;
        V3 pos = *get_pos(a);
        STUN(e->f, self, &pos, a);
    }
}
