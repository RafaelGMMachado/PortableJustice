#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 off; s16 pad; void *ti; } VT0;
typedef struct { s16 d; s16 i; V3 *(*f)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;

extern void ActionProp_type(void);
extern void GameObject_type(void);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void *FUN_001846f0(char *, V3 *, s32, s32);
extern void FUN_002537d8(void *);
extern void *lump_get_entry(char *, const char *, s32);
extern void FUN_001a43f8(void *, void *, f32);
extern char D_003E13F8[];
extern char D_003E1408[];
extern char D_003E1418[];
extern char D_003E1428[];
extern char D_003F9148[];

static inline void *dcast(char *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return lib_dynamic_cast(vt->ti, (void *)ActionProp_type, 1, p + vt->off, (void *)GameObject_type, p);
}

static inline V3 get_pos(Obj *self)
{
    VEnt *e = &self->vt[1];
    return *e->f((char *)self + e->d);
}

void *FUN_002539c8(s32 team, Obj *self)
{
    char *name;
    void *o;
    V3 pos;

    if (self) {
        switch (team) {
        case 1:
            name = D_003E1408;
            break;
        case 2:
            name = D_003E1418;
            break;
        case 0:
        default:
            name = D_003E13F8;
            break;
        }
        pos = get_pos(self);
        o = dcast(FUN_001846f0(name, &pos, 0, 0));
        if (o)
            FUN_002537d8(o);
        FUN_001a43f8(lump_get_entry(D_003F9148, D_003E1428, 1), o, 1.0f);
        return o;
    }
    return 0;
}
