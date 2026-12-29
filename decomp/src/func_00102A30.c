/* Comando de script: remove do mapa os objetos de dois tipos e os marcados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VT { s16 off; s16 pad; void *(*type)(void); } VT;
typedef struct Obj { VT *vt; } Obj;

extern void FUN_00182890(BYREF(V3) lo, BYREF(V3) hi, Obj **list, s32 max);
extern s64 actor_get_flags(void *);
extern s32 lib_type_info_equal(void *a, void *b);
extern void *FUN_00380e10(void);
extern void *FUN_00380e68(void);
extern void FUN_00182110(void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 script_reapEnemies(void)
{
    Obj *list[512];
    V3 lo;
    V3 hi;
    s32 i;

    v3_set(&lo, -60000.0f, -60000.0f, -60000.0f);
    v3_set(&hi, 60000.0f, 60000.0f, 60000.0f);
    FUN_00182890(BYREF_ARG(lo), BYREF_ARG(hi), list, 512);
    for (i = 0; list[i]; i++) {
        Obj *o = list[i];
        void *t;

        if (((actor_get_flags(o) & 0x80000) && (actor_get_flags(o) & 0x800000)) ||
            (t = o->vt->type(), lib_type_info_equal(t, FUN_00380e10())) ||
            (t = o->vt->type(), lib_type_info_equal(t, FUN_00380e68()))) {
            if (!(actor_get_flags(o) & 0x100000))
                FUN_00182110(o);
        }
    }
    return 0;
}
