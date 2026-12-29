/* FUN_002a1510: registra self na lista do dono (virtual) ou, sem dono, na do grupo dado pelos bits 50..55. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 pad; void *(*fn)(void *); } VE;
typedef struct Obj {
    VE *vt;
    char p4[0x1C];
    s32 link[3];        /* 0x20 */
    char *name;         /* 0x2C */
    char p30[0x10];
    u64 flags;          /* 0x40 */
} Obj;
typedef struct Group { char p0[0x68]; char list[4]; } Group;

extern s64 actor_get_flags(Obj *);
extern s32 lib_strcasecmp(const char *, const char *);
extern void FUN_002a13d8(void *);
extern Group *handle_target(void *);
extern void FUN_00174bc8(void *list, void *link, void *obj);
extern char D_003F98E8[];
extern void *D_006CA758[];

static inline void *owner(Obj *o) { VE *e = &o->vt[44]; return e->fn((char *)o + e->d); }
static inline Group *h_get(void **h) { if (*h == 0) return 0; return handle_target(h); }

void FUN_002a1510(Obj *self)
{
    if (actor_get_flags(self) & 0x800000)
        return;
    if (!lib_strcasecmp(self->name, D_003F98E8))
        return;
    if (owner(self)) {
        FUN_002a13d8(owner(self));
    } else {
        u32 id = (u8)(self->flags >> 50) & 0x3F;

        if (id != 0x3F) {
            if (id < 16) {
                Group *g = h_get(&D_006CA758[id]);
                FUN_00174bc8(g->list, self->link, self);
            }
        }
    }
}
