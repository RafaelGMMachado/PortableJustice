extern char D_003BA618[];
extern char D_003DDC38[];
extern char D_003DDC48[];
extern char D_003F8D60[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_002271c8(Obj *o)
{
    FUN_0019e3d8(o, 50, 4, D_003DDC38, D_003DDC48, D_003F8D60);
    o->vt = D_003BA618;
    o->x368 = 0;
    o->x36C = 0;
    o->x374 = 0;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x36C = 1;
    return o;
}
