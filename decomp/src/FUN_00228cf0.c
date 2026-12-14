extern char D_003BA748[];
extern char D_003F8D88[];
extern char D_003DDE20[];
extern char D_003F8D90[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_00228cf0(Obj *o)
{
    FUN_0019e3d8(o, 43, 4, D_003F8D88, D_003DDE20, D_003F8D90);
    o->vt = D_003BA748;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
