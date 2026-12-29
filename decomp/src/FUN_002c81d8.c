#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI))); typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; void *fn; } VEnt;

typedef struct Obj { char *vt; } Obj;
typedef struct Cmd { s32 pad0[2]; char *vt; } Cmd;

typedef struct Node {
    struct Node *next;
    s32 pad4[2];
    Obj *obj;
} Node;

typedef struct {
    char pad0[0x498];
    V3 base;              /* 0x498 */
    char pad4A4[0x30];
    s32 count;            /* 0x4D4 */
    char pad4D8[0x14];
    void *widget[3];      /* 0x4EC */
    Node *node;           /* 0x4F8 */
    void *handle[6];      /* 0x4FC */
    Obj *item[6];         /* 0x514 */
    V3 slot[12];          /* 0x52C */
} Self;

extern Node *D_003FBB38;
extern Obj *D_006C2DCC[];
extern void *EffectFireResistance_type(void);
extern void *FUN_0017b380(u32 size);
extern Cmd *EffectFireResistance_construct(void *mem, Obj *o);
extern void handle_set(void *handle, Obj *o);
#ifdef __mips__
extern void *PlanerForceField_construct_002a79c8(void *mem, s32 owner, V3 *pos, f32 a, f32 b, s32 a3, f32 c, s32 kind, s32 t1);
#else
extern void *PlanerForceField_construct_002a79c8(void *mem, s32 owner, V3 *pos, s32 a3, s32 kind, s32 t1, f32 a, f32 b, f32 c);
#endif
extern void FUN_002a8330(void *w, s32 mode);
extern s64 actor_get_flags(void *w);
extern void FUN_00188fd0(void *w, s64 flags);
extern void FUN_002c5898(Self *self, s32 mode);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}



void FUN_002c81d8(Self *self)
{
    Obj *list[6];
    s32 i;
    s32 j;
    s32 k;
    f32 range;

    self->node = D_003FBB38;
    for (i = 0; i < 6; i++) {
        Cmd *cmd = 0;
        Obj *o = self->node->obj;
        VEnt *e;
        Obj *r;
        VEnt *isa;
        char *that;

        list[i] = o;
        e = (VEnt *)(o->vt + 0x150);
        r = ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
        isa = (VEnt *)(r->vt + 0x20);
        that = (char *)r + isa->delta;
        if (!((s32 (*)(void *, void *))isa->fn)(that, EffectFireResistance_type())) {
            VEnt *add;
            Obj *r2;
            cmd = EffectFireResistance_construct(FUN_0017b380(0xC), o);
            e = (VEnt *)(o->vt + 0x150);
            r2 = ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
            add = (VEnt *)(r2->vt + 0x10);
            if (((s32 (*)(void *, void *))add->fn)((char *)r2 + add->delta, cmd))
                goto next;
        }
        if (cmd) {
            VEnt *d = (VEnt *)(cmd->vt + 0xA8);
            ((void (*)(void *, s32))d->fn)((char *)cmd + d->delta, 3);
        }
    next:
        self->node = self->node->next;
    }

    range = 10.0f;
    for (j = 0; j < 6; j++) {
        V3 p;
        VEnt *e = (VEnt *)(list[j]->vt + 0x8);
        p = *((V3 *(*)(void *))e->fn)((char *)list[j] + e->delta);
        if (p.x < 0.0f) {
            if (780.0f - p.y < range) {
                handle_set(&self->handle[0], list[j]);
                self->item[0] = list[j];
            } else if (420.0f - p.y < range) {
                handle_set(&self->handle[1], list[j]);
                self->item[1] = list[j];
            } else if (60.0f - p.y < range) {
                handle_set(&self->handle[2], list[j]);
                self->item[2] = list[j];
            }
        } else {
            if (780.0f - p.y < range) {
                handle_set(&self->handle[5], list[j]);
                self->item[5] = list[j];
            } else if (420.0f - p.y < range) {
                handle_set(&self->handle[4], list[j]);
                self->item[4] = list[j];
            } else if (60.0f - p.y < range) {
                handle_set(&self->handle[3], list[j]);
                self->item[3] = list[j];
            }
        }
    }

    {
    V3 pos[3];
    { V3 *p = pos;
    v3_set(p, 0.0f, 240.0f, -10.0f); p++;
    v3_set(p, 0.0f, 600.0f, -10.0f); p++;
    v3_set(p, 0.0f, 960.0f, -10.0f); }

    k = 0;
    lp: {
        void **w;
        void *m;
        { void **base = self->widget; w = base + k; }
#ifdef __mips__
        *w = PlanerForceField_construct_002a79c8(FUN_0017b380(0x78), 0, &pos[k], 190.0f, 275.0f, 0x3FFF, 15.0f, 1, 1);
#else
        *w = PlanerForceField_construct_002a79c8(FUN_0017b380(0x78), 0, &pos[k], 0x3FFF, 1, 1, 190.0f, 275.0f, 15.0f);
#endif
        FUN_002a8330(*w, 2);
        FUN_00188fd0(*w, actor_get_flags(*w) | (((s64)0x9004 << 24) | 0x2200));
        k++; if (k < 3) goto lp;
    }

    self->count = 0;
    {
        VEnt *e = (VEnt *)(D_006C2DCC[0]->vt + 0x8);
        self->base = *((V3 *(*)(void *))e->fn)((char *)D_006C2DCC[0] + e->delta);
    }
    {
        V3 t;
        v3_set(&t, -180.0f, 660.0f, 0.0f); self->slot[0] = t;
        v3_set(&t, -180.0f, 900.0f, 0.0f); self->slot[1] = t;
        v3_set(&t, -180.0f, 300.0f, 0.0f); self->slot[2] = t;
        v3_set(&t, -180.0f, 540.0f, 0.0f); self->slot[3] = t;
        v3_set(&t, -180.0f, -60.0f, 0.0f); self->slot[4] = t;
        v3_set(&t, -180.0f, 180.0f, 0.0f); self->slot[5] = t;
        v3_set(&t, 180.0f, -60.0f, 0.0f); self->slot[6] = t;
        v3_set(&t, 180.0f, 180.0f, 0.0f); self->slot[7] = t;
        v3_set(&t, 180.0f, 300.0f, 0.0f); self->slot[8] = t;
        v3_set(&t, 180.0f, 540.0f, 0.0f); self->slot[9] = t;
        v3_set(&t, 180.0f, 660.0f, 0.0f); self->slot[10] = t;
        v3_set(&t, 180.0f, 900.0f, 0.0f); self->slot[11] = t;
    }
    }
    FUN_002c5898(self, 2);
}
