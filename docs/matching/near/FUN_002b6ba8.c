typedef signed char s8;
typedef int s32;
typedef float f32;

struct Mover {
    char *vt;
    s32 w[3];
    f32 f;
    s8 b;
};

extern char D_003C3710[];
extern f32 D_003F737C;
void FUN_00395618(void *);

struct Mover *FUN_002b6ba8(struct Mover *o)
{
    FUN_00395618(o);
    o->w[0] = 0;
    o->vt = D_003C3710;
    o->w[2] = 0;
    o->w[1] = 0;
    o->f = -D_003F737C / 60.0f;
    o->b = 0;
    return o;
}
