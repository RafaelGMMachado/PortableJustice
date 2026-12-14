extern char D_003B9E20[];
extern char D_003DCE58[];
extern char D_003DCE68[];
extern char D_003DCE80[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_0021c4c0(Obj *o)
{
    FUN_0019e3d8(o, 41, 1, D_003DCE58, D_003DCE68, D_003DCE80);
    o->vt = D_003B9E20;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
