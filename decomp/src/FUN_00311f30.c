/* FUN_00311f30: onda de impacto: acerta os herois e os objetos das duas listas dentro do raio (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Node {
    struct Node *next;
    char pad4[8];
    Obj *obj;                   /* 0x0C */
} Node;

typedef struct List {
    char pad0[0x15C];
    Node *head;                 /* 0x15C */
} List;

typedef struct Msg {
    char pad0[8];
    s32 a;                      /* 0x08 */
    s32 b;                      /* 0x0C */
} Msg;

typedef struct Self {
    char pad0[8];
    s32 active;                 /* 0x08 */
    s32 done;                   /* 0x0C */
    s32 p10;
    s32 hit;                    /* 0x14 */
    f32 radius;                 /* 0x18 */
    char pad1C[0x14];
    char owner[8];              /* 0x30 */
    V3 pos;                     /* 0x38 */
    char pad44[0x68];
    char allies[4];             /* 0xAC */
    char others[0x1C];          /* 0xB0 */
    Msg msg;                    /* 0xCC */
} Self;

typedef struct Game {
    char pad0[0x6C];
    Obj *first;                 /* 0x06C */
    char pad70[0xB4];
    Obj *second;                /* 0x124 */
} Game;

typedef struct Level {
    char pad0[0x494];
    s32 shake;                  /* 0x494 */
} Level;

typedef V3 *(*PosFn)(void *self);

extern char D_006C2D60[];
asm(".extern D_003F9AA8, 16");
extern union { Level *ptr; s32 word; } D_003F9AA8;

extern void *handle_target(void *handle);
extern void FUN_0013bfd0(void *target, s32 a, s32 b, s32 c);
extern s32 FUN_00174bc8(Msg *msg, void *from, void *target);
extern f32 sqrtf(f32);

static inline V3 *pos_of(Obj *o)
{
    return ((PosFn)o->vt[1].fn)((char *)o + o->vt[1].delta);
}

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

static inline void strike(Self *self, void *target)
{
    FUN_0013bfd0(target, self->msg.a, self->msg.b, 900);
}

void FUN_00311f30(Self *self)
{
    if (self->active) {
        Game *g = (Game *)D_006C2D60;
        V3 a;
        V3 b;
        V3 c;
        f32 da;
        f32 db;
        Node *n;

        a = *pos_of(g->first);
        b = *pos_of(g->second);
        da = dist(&self->pos, &a);
        db = dist(&self->pos, &b);
        if (da < self->radius) {
            strike(self, g->first);
            FUN_00174bc8(&self->msg, (char *)handle_target(self->owner) + 0x20, g->first);
            self->hit = 1;
        }
        if (db < self->radius) {
            strike(self, g->second);
            FUN_00174bc8(&self->msg, (char *)handle_target(self->owner) + 0x20, g->second);
            self->hit = 1;
        }
        c = *pos_of(handle_target(self->owner));
        if (dist(&self->pos, &c) < self->radius) {
            strike(self, handle_target(self->owner));
            FUN_00174bc8(&self->msg, (char *)handle_target(self->owner) + 0x20, handle_target(self->owner));
            self->hit = 1;
            D_003F9AA8.ptr->shake = 1;
        }
        for (n = ((List *)handle_target(self->allies))->head; n; n = n->next) {
            Obj *o = n->obj;

            if (dist(&self->pos, pos_of(o)) < self->radius) {
                strike(self, o);
                self->hit = 1;
            }
        }
        for (n = ((List *)handle_target(self->others))->head; n; n = n->next) {
            Obj *o = n->obj;

            if (dist(&self->pos, pos_of(o)) < self->radius) {
                strike(self, o);
                self->hit = 1;
            }
        }
    }
    self->done = 1;
}
