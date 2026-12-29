typedef int s32;
struct O {
    char pad0[0xA8];
    int sub[2];
    int a;
    char pad1[0x1C];
    int b;
    char pad2[0x1C];
    int c;
    char pad3[0x1C];
    int d;
    char pad4[0x14C];
    char *src;
};
extern void FUN_00108588(void *, int);
extern int FUN_001ca4f0(struct O *);

void FUN_001ca590(struct O *o)
{
    char *src;
    int t;

    if (FUN_001ca4f0(o) == 1) {
        src = o->src;
        t = *(int *)(src + 0x294);
        o->a = t;
        t = *(int *)(src + 0x29C);
        o->b = t;
        t = *(int *)(src + 0x29C);
        o->c = t;
        t = *(int *)(src + 0x29C);
    } else {
        if (FUN_001ca4f0(o) == 4) {
            src = o->src;
            t = *(int *)(src + 0x2BC);
            o->a = t;
            t = *(int *)(src + 0x2C4);
            o->b = t;
            t = *(int *)(src + 0x2C4);
            o->c = t;
            t = *(int *)(src + 0x2C4);
        } else {
            src = o->src;
            t = *(int *)(src + 0x214);
            o->a = t;
            t = *(int *)(src + 0x214);
            o->b = t;
            t = *(int *)(src + 0x22C);
            o->c = t;
            t = *(int *)(src + 0x22C);
        }
    }
    o->d = t;
    FUN_00108588(o->sub, 4);
}
