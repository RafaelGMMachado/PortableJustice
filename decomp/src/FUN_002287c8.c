extern char D_003BA6B0[];
extern char D_003DDCF8[];
extern char D_003DDD08[];
extern char D_003DDD20[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_002287c8(Obj *o)
{
    FUN_0019e3d8(o, 44, 4, D_003DDCF8, D_003DDD08, D_003DDD20);
    o->vt = D_003BA6B0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
