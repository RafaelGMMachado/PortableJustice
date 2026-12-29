#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; char pad4[0x28]; char *name; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *out, void *ctx, s32 id);
extern char *FUN_0019d240(Str *s);
extern char *FUN_0019d248(Str *s);

extern void FUN_00182890(V3 *lo, V3 *hi, Obj **out, s32 max);
extern s32 lib_strcasecmp(char *a, char *b);
extern s32 FUN_00253db8(Obj *o);
extern s64 D_003F7D88;

static inline f32 vgetf(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Comando de script: acha, em volta do ator, o objeto de nome args[2] (nomes sao hipoteses). */
s32 FUN_00262970(void *ctx, s32 *args) {
    Obj *found = 0;
    Handle h;
    Str name;
    V3 pos;
    Obj *list[0x40];
    V3 lo;
    V3 hi;
    f32 r;
    s64 old;
    Obj **p;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        FUN_0019d198(&name, ctx, args[2]);
        pos = *vpos(FUN_00393d48(&h));
        r = vgetf(FUN_00393d48(&h), 5);
        old = D_003F7D88;
        D_003F7D88 = (s64)0x8000 << 20;
        v3_set(&lo, pos.x - r, pos.y - r, pos.z - r);
        v3_set(&hi, pos.x + r, pos.y + r, pos.z + r);
        FUN_00182890(&lo, &hi, list, 0x40);
        D_003F7D88 = old;
        for (p = list; *p != 0; p++) {
            char *n = (*p)->name;
            if (lib_strcasecmp(n, FUN_0019d248(&name)) == 0) {
                found = *p;
                break;
            }
        }
    }
    return FUN_00253db8(found);
}
