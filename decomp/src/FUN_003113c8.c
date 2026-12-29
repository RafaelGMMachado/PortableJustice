/* FUN_003113c8: liga os objetos da cena pelo nome e guarda as posicoes deles (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct Obj { char *vt; char pad4[0x60 - 4]; char link[4]; } Obj;
typedef struct { s16 delta; s16 pad; void (*fn)(void *); } VVoid;
typedef struct { s16 delta; s16 pad; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 pad; void (*fn)(void *, s32); } VInt;
typedef struct { void *p; } Handle;

typedef struct {
    s64 state;                  /* 0x00 */
    char pad8[0x30 - 8];
    Handle owner;               /* 0x30 */
    Handle extra;               /* 0x34 */
    char pad38[0x7C - 0x38];
    Handle a;                   /* 0x7C */
    Handle b;                   /* 0x80 */
    Handle c;                   /* 0x84 */
    V3 posA;                    /* 0x88 */
    V3 posB;                    /* 0x94 */
    V3 posC;                    /* 0xA0 */
    Handle d;                   /* 0xAC */
    Handle e;                   /* 0xB0 */
    V3 posD;                    /* 0xB4 */
    V3 posE;                    /* 0xC0 */
} Self;

extern char D_003EB368[];
extern char D_003EB378[];
extern char D_003EB388[];
extern char D_003EB398[];
extern char D_003EB3A8[];
extern char D_003EB3B8[];
extern char D_003F9E20[];

extern void handle_set(void *, void *);
extern Obj *handle_target(void *);
extern Obj *FUN_00184158(char *);

static inline void hide(Obj *o) { VVoid *e = (VVoid *)(o->vt + 0xB8); e->fn((char *)o + e->delta); }
static inline V3 *pos(Obj *o) { VPos *e = (VPos *)(o->vt + 8); return e->fn((char *)o + e->delta); }
static inline void setframe(Obj *o, s32 n) { VInt *e = (VInt *)(o->vt + 0x110); e->fn((char *)o + e->delta, n); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

void FUN_003113c8(Self *self, void *owner)
{
    Obj *o;
    V3 t;

    handle_set(&self->owner, owner);
    self->state = 1;

    o = FUN_00184158(D_003EB368);
    if (o) {
        handle_set(&self->a, o);
        hide(handle_target(&self->a));
        self->posA = *pos(o);
    }
    o = FUN_00184158(D_003EB378);
    if (o) {
        handle_set(&self->b, o);
        hide(handle_target(&self->b));
        self->posB = *pos(o);
    }
    o = FUN_00184158(D_003EB388);
    if (o) {
        handle_set(&self->c, o);
        hide(handle_target(&self->c));
        self->posC = *pos(o);
    }
    setframe(handle_target(&self->b), -1);
    setframe(handle_target(&self->c), -1);
    v3_set(&t, 0.0f, -485.0f, 0.0f);
    self->posD = t;
    v3_set(&t, 0.0f, 478.0f, 0.0f);
    self->posE = t;
    o = FUN_00184158(D_003EB398);
    if (o) {
        handle_set(&self->d, o);
        self->posD = *pos(o);
    }
    o = FUN_00184158(D_003EB3A8);
    if (o) {
        handle_set(&self->e, o);
        self->posE = *pos(o);
    }
    {
        Obj *x = FUN_00184158(D_003F9E20);
        Obj *p;

        if (x)
            handle_set(&self->extra, x);
        p = FUN_00184158(D_003EB3B8);
        if (p && x)
            handle_set(x->link, p);
    }
}
