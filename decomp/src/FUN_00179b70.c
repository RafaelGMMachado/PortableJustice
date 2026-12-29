#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *fn; };
struct VObj { struct VEnt *vt; };
struct Pair { s32 a; s32 b; };
asm(".extern D_003F7C50, 1");
extern s8 D_003F7C50;
extern s8 D_003F758C;
extern s8 D_003FAE9E;
extern char D_003F7C58[], D_003F7C60[], D_003D0880[], D_003D0890[], D_003D08A0[];
extern void lib_sprintf(char *, char *, s32);
extern void *lump_get(char *);
extern void *FUN_0019d8e0(void);
extern void FUN_0019d9b0(void *, char *, char *);
extern void *level_script_get(void);
extern struct VObj *FUN_00380ef8(void *);
extern struct Pair *lump_find_entry(void *, char *, s32);
extern void FUN_00184930(s32, s32);
#define VF(o, off) (*(void **)((char *)(o)->vt + (off)))
#define VD(o, off) ((char *)(o) + *(s16 *)((char *)(o)->vt + (off) - 4))
typedef void (*Fn1)(void *, char *);

void FUN_00179b70(s32 arg0)
{
    char buf[0x50];
    void *h;
    struct VObj *o;
    struct VEnt *e;
    char *th;
    Fn1 fn;
    lib_sprintf(buf, D_003F7C58, arg0);
    h = lump_get(buf);
    FUN_0019d9b0(FUN_0019d8e0(), D_003D0880, buf);
    if (D_003FAE9E != 0) {
        D_003FAE9E = 0;
        D_003F758C = 3;
    } else {
        D_003F758C = 0;
    }
    if (D_003F7C50 == 0) {
        o = FUN_00380ef8(level_script_get());
        e = o->vt;
        th = (char *)o + e[4].delta;
        fn = (Fn1)e[4].fn;
        fn(th, D_003D0890);
    }
    if (h != 0) {
        FUN_00184930(lump_find_entry(h, D_003D08A0, 1)->b, 0);
    }
    if (D_003F7C50 == 0) {
        o = FUN_00380ef8(level_script_get());
        e = o->vt;
        th = (char *)o + e[4].delta;
        fn = (Fn1)e[4].fn;
        fn(th, D_003F7C60);
    }
}
