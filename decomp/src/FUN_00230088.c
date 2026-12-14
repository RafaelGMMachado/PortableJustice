extern char D_003BAC50[];
extern char D_003DE608[];
extern char D_003F8E58[];
extern char D_003DE618[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_00230088(Obj *o, int arg1, int arg2)
{
    FUN_0019e3d8(o, arg1, arg2, D_003DE608, D_003F8E58, D_003DE618);
    o->vt = D_003BAC50;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
