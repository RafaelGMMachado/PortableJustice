/* Hypothesis: script command FUN_00321208(self): finds an object by name, moves every active player
   near it and plays a sound there. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
    char pad4[0x3FC - 4];
    s32 f3FC;
} Obj;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Player {
    char pad0[0x6C];
    Obj *obj;                  /* 0x6C */
    char pad70[0xB8 - 0x70];
} Player;

typedef struct Handle {
    Obj *o;
    s32 pad[3];
} Handle;

extern Player D_006C2D60[];
extern s32 D_003FABE0[2];
extern s32 D_003FABCC;
extern char D_003FA088[];
extern char D_003EC758[];
extern char D_003EC768[];
extern void *FUN_001889d8(void *, char *, s32);
extern void FUN_00184030(void *, Obj **, s32);
extern V3 FUN_00182c38(BYREF(V3), s32, s32, s8 *, s32);
extern void FUN_001cd6c0(Obj *, V3 *);
extern void FUN_00117160(s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline void *vcall(Obj *o, s32 n)
{
    return o->vt[n].f((char *)o + o->vt[n].d);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void FUN_00321208(void *self)
{
    void *obj = FUN_001889d8(self, D_003FA088, 0);

    if (obj != 0) {
        Handle h;
        s32 i;

        FUN_00184030(obj, &h.o, 2);
        if (h.o != 0) {
            V3 pos;
            V3 p;

            v3_zero(&pos);
            p = *(V3 *)vcall(h.o, 1);
            pos = p;
            {
                V3 r = FUN_00182c38(BYREF_ARG(p), 0x5A, 0x18, 0, 0);

                pos = r;
            }
            for (i = 0; i < D_003FABCC; i++) {
                Obj *o = D_006C2D60[D_003FABE0[i]].obj;

                FUN_001cd6c0(o, &pos);
                *&o->f3FC = 1;
            }
            FUN_00117160(5, 1);
            FUN_001a4640(lump_get_entry(D_003EC758, D_003EC768, 1), &pos, 1.0f);
        }
    }
}
