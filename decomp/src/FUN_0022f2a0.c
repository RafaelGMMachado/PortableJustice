extern char D_003BAA88[];
extern char D_003F8E08[];
extern char D_003DE310[];
extern char D_003F8E10[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_0022f2a0(Obj *o, int arg1, int arg2)
{
    FUN_0019e3d8(o, arg1, arg2, D_003F8E08, D_003DE310, D_003F8E10);
    o->vt = D_003BAA88;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x36C = 1;
    o->x364 = 0;
    return o;
}
