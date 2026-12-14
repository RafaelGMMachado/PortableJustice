typedef struct Xf { int w[12]; } Xf;
typedef struct Obj {
    char pad0[0x300];
    Xf a;
    Xf b;
    char pad1[0x3CC - 0x360];
    int flag;
} Obj;

void FUN_00112d58(Obj *o, Xf *src)
{
    if (o->flag != 0) {
        o->b = *src;
        o->flag = 0;
    }
    o->a = *src;
}
