extern char D_003BB540[];
extern char D_003F9018[];
extern char D_003DFD30[];
extern char D_003F9020[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_00240560(Obj *o)
{
    FUN_0019e3d8(o, 64, 11, D_003F9018, D_003DFD30, D_003F9020);
    o->vt = D_003BB540;
    o->x368 = 1;
    o->x36C = 1;
    o->x374 = 0;
    o->x370 = 0;
    o->x360 = 1;
    o->x364 = 1;
    return o;
}
