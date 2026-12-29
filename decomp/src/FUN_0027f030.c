#include "../include/function_names.h"
#include "../include/common.h"

struct VT0 { s16 off; s16 pad; void *ti; };

typedef struct In27f030 {
    char pad[8];
    f32 f8;
} In27f030;

typedef struct Self27f030 {
    char pad[4];
    In27f030 *p4;
    char pad8[0xC];
    s32 f14;
} Self27f030;

typedef struct Tgt27f030 {
    char pad[0x3DC];
    s32 f3DC;
} Tgt27f030;

extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00163408(f32, f32, void *, s32, u32, s32, s32, s32, s32);
extern char Player_type[];
extern char GameObject_type[];

static inline Tgt27f030 *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, Player_type, 1, p + vt->off, GameObject_type, p);
}

void GorilliaShockRifleEffect_v6(Self27f030 *self, s32 a1, char *obj, s32 a3, s32 a4)
{
    u32 flags = 0;

    if (self->f14 == 1) {
        if (actor_get_flags(obj) & 0x100000) {
            if (dcast(obj)->f3DC != 0)
                flags |= 0x40000000;
        }
    }
    FUN_00163408(self->p4->f8, self->p4->f8, obj, a1, flags, 0, a3, a4, 0);
}
