/* FUN_002f64e8: conta os objetos vivos dos dois tipos de D_003F9C40. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct VE { s16 d; s16 pad; void *fn; } VE;
typedef struct Ent { VE *vt; } Ent;
typedef struct { s32 v[2]; } Ids;

extern Ids D_003F9C40[];
extern void FUN_00184458(s32 id, Ent **out, s32 max);

static inline Ent *part(Ent *o) { VE *e = &o->vt[41]; return ((Ent *(*)(void *))e->fn)((char *)o + e->d); }
static inline f32 value(Ent *o) { VE *e = &o->vt[11]; return ((f32 (*)(void *))e->fn)((char *)o + e->d); }

s32 FUN_002f64e8(void)
{
    Ent *list[32];
    Ids ids = D_003F9C40[0];
    s32 i;
    s32 n = 0;

    for (i = 0; i < 2; i++) {
        s32 k;

        FUN_00184458(ids.v[i], list, 32);
        for (k = 0; list[k]; k++) {
            if (value(part(list[k])) > 0.0f)
                n++;
        }
    }
    return n;
}
