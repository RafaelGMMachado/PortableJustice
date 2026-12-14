typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

struct V { s32 x, y, z; };

struct O {
    char p[0x48C];
    s32 f48C;
    s32 f490;
    char q[0x568 - 0x494];
    struct V v568;
};

extern void FUN_002caaf0(void *, s32);

static inline void vzero(struct V *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

void FUN_002eb990(struct O *o)
{
    struct V t;

    FUN_002caaf0(o, 3);
    vzero(&t);
    o->f48C = 8;
    o->f490 = 0;
    o->v568 = t;
}
