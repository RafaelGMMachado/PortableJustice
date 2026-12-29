#include "../include/function_names.h"
typedef struct Obj {
    char s0[0x100];
    char s1[0x100];
    char s2[0x100];
    int f300;
    int f304;
    char sub[0x58];
    int f360;
    int f364;
    int f368;
    int f36c;
    int f370;
    int f374;
    char *f378;
} Obj;
extern char D_003B7200[];
extern void PowerData_construct(void *p);
extern void lib_strncpy(void *dst, char *src, int n);

Obj *Skill_construct(Obj *o, int a, int b, char *s_a, char *s_b, char *s_c)
{
    int *q;
    o->f378 = D_003B7200;
    o->f300 = a;
    o->f304 = b;
    PowerData_construct(o->sub);
    q = &o->f360;
    o->f360 = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    if (s_c) {
        lib_strncpy(o, s_c, 0xFF);
        o->s0[0xFF] = 0;
    }
    if (s_b) {
        lib_strncpy(o->s2, s_b, 0xFF);
        o->s2[0xFF] = 0;
    }
    if (s_a) {
        lib_strncpy(o->s1, s_a, 0xFF);
        o->s2[0xFF] = 0;
    }
    return o;
}
