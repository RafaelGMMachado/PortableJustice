/* FUN_002c8a10 (boss::BigBrainiac): na 1a vez toca a animacao; aplica o deslocamento invertido e passa ao estado 3/5. Nomes sao hipoteses. */
typedef short s16; typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Obj {
    VE *vt;
    char p4[0x488];
    V3 off;             /* 0x48C */
    char p498[0x130];
    s32 started;        /* 0x5C8 */
} Obj;

extern char D_003E6CD0[];
extern void FUN_002cae10(Obj *, char *);
extern s32 FUN_002c5898(Obj *, s32);
extern s32 FUN_002c58a8(Obj *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline V3 *v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); return r; }

s32 FUN_002c8a10(Obj *self)
{
    V3 v;
    Any *a;
    Any *b;
    Any *c;

    if (!self->started) {
        FUN_002cae10(self, D_003E6CD0);
        self->started = 1;
    }
    a = self->vt[36].fn((char *)self + self->vt[36].d);
    b = a->vt[9].fn((char *)a + a->vt[9].d);
    c = b->vt[6].fn((char *)b + b->vt[6].d);
    c->vt[7].fn((char *)c + c->vt[7].d, v3_neg(&v, &self->off));
    FUN_002c5898(self, 3);
    FUN_002c58a8(self, 5);
    return 1;
}
