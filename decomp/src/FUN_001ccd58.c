typedef short s16;
typedef int s32;
typedef struct VE { s16 delta; s16 index; void (*fn)(void *); } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Slot { Obj *obj; char pad4[184 - 4]; } Slot;
typedef struct Mgr { char pad0[112]; Slot slots[4]; } Mgr;
typedef struct G { Mgr mgr; } G;
extern G D_006C2D60;
extern void FUN_001e3790(void *);

static inline void destroy(Mgr *m, s32 i)
{
    Obj *obj = m->slots[i].obj;
    if (obj != 0) {
        VE *e = &obj->vt[3];
        e->fn((char *)obj + e->delta);
        FUN_001e3790(obj);
        m->slots[i].obj = 0;
    }
}

void FUN_001ccd58(s32 arg0)
{
    destroy(&D_006C2D60.mgr, arg0);
}
