#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Point {
    f32 x;
    f32 y;
    char pad8[0x3C];
    struct Point *next;
} Point;

typedef struct Path {
    char pad0[0xC];
    Point *points;
    char pad10[0x18];
    struct Path *next;
} Path;

typedef struct Group {
    char pad0[0x34];
    Path *paths;
    char pad38[8];
    struct Group *next;
} Group;

typedef struct {
    char pad0[0x40];
    f32 t;
    char pad44[0xBC];
    Group *from;
    char pad104[0x9C];
    Group *to;
    char pad1A4[0x2C];
    s32 active;
} Obj;

typedef struct {
    f64 x;
    f64 y;
} DPoint;

extern DPoint D_006D42D0[];

void FUN_00329d50(Obj *, s32, s32, s32);
f64 lib_fptodp(f32);

static inline void put(f64 *out, f32 v) {
    *out = lib_fptodp(v);
}

void FMorph_v24(Obj *self, s32 unused, s32 arg2, s32 arg3) {
    Group *a;
    Group *b;

    if (self->active == 0) {
        return;
    }
    a = self->from;
    if (a == 0) {
        return;
    }
    b = self->to;
    if (b == 0) {
        return;
    }
    do {
        Path *p;
        Path *q = b->paths;

        for (p = a->paths; p != 0; p = p->next) {
            Point *u = p->points;
            Point *v = q->points;
            s32 n = 0;

            while (u != 0) {
put(&D_006D42D0[n].x, u->x + self->t * (v->x - u->x));
put(&D_006D42D0[n].y, u->y + self->t * (v->y - u->y));
n++;
                u = u->next;
                v = v->next;
            }
            FUN_00329d50(self, n - 1, arg2, arg3);
            q = q->next;
        }
        a = a->next;
        b = b->next;
    } while (a != 0);
}
