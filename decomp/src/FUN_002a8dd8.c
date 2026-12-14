/* Builds object o: copies the 12-byte vector *v to a local, calls base init, sets vtable, calls subobject inits. */
struct V { int a; int b; int c; };
struct O { char *vt; char pad[0x54]; };
extern char D_003C1048[];
extern void FUN_002c0018(struct O *, int, struct V *, int);
extern void FUN_00181ce8(void *);
extern void FUN_002bf958(void *);
extern void FUN_00181e88(struct O *);
extern void FUN_00258288(struct O *);

struct O *FUN_002a8dd8(struct O *o, int a1, struct V *v, int a3)
{
    struct V t = *v;

    FUN_002c0018(o, a1, &t, a3);
    o->vt = D_003C1048;
    FUN_00181ce8(o);
    return o;
}
