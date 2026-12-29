#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;
typedef struct { s16 off; s16 pad; void *ti; } VT0;

extern Handle D_006CBD60[];
extern void *handle_target(Handle *);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void boss_SparkPlug_type(void);
extern void GameObject_type(void);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002d8ca8(void *, s32);

static inline void *dcast(char *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return lib_dynamic_cast(vt->ti, (void *)boss_SparkPlug_type, 1, p + vt->off, (void *)GameObject_type, p);
}

void FUN_002d3f90(void *self, s32 mode)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_006CBD60[i].p) {
            void *o = dcast(handle_target(&D_006CBD60[i]));

            if (o && !(actor_get_flags(o) & 0x800000)) {
                if (mode == 0)
                    FUN_00188fd0(o, actor_get_flags(o) | ((s64)0x8000 << 24));
                else if (mode == 1 || mode == 2)
                    FUN_00188fd0(o, actor_get_flags(o) & ~((s64)0x8000 << 24));
                FUN_002d8ca8(o, mode);
            }
        }
    }
}
