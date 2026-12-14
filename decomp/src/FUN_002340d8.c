extern char D_003BACF0[];
extern char D_003F8E70[];
extern char D_003DE870[];
extern char D_003DE888[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_002340d8(Obj *o, int arg1, int arg2)
{
    FUN_0019e3d8(o, arg1, arg2, D_003F8E70, D_003DE870, D_003DE888);
    o->vt = D_003BACF0;
    return o;
}
