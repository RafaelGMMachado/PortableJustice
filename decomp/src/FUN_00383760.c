typedef int s32;
typedef float f32;

struct V { int a, b, c; };

void FUN_00143180(f32, char *, struct V *, struct V *);

void FUN_00383760(char *o, struct V *p, struct V *q)
{
    struct V v1 = *p;
    struct V v2 = *q;
    FUN_00143180(1.0f, o + 8, &v1, &v2);
}
