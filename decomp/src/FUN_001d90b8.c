typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { s32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Move { s32 f0; void *anim; } Move;

typedef struct Owner {
    Obj o;
    char p4[0xA4];
    char model[0x1B8];    /* 0xA8 */
    Move *moves;          /* 0x260 */
} Owner;

struct Self {
    Owner *owner;         /* 0x00 */
    s32 start;            /* 0x04 */
    s32 end;              /* 0x08 */
    char pC[4];
    u8 state;             /* 0x10 */
    char p11[3];
    s32 kind;             /* 0x14 */
};

extern f32 D_003F737C;
extern s32 D_003F736C;

extern void FUN_001d9220(struct Self *);
extern s32 FUN_001085f8(void *);
extern void FUN_00106a88(f32, void *, void *, s32);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void v3_zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }

void FUN_001d90b8(struct Self *self)
{
    if (self->state == 0 || self->state == 2) {
        Owner *owner = self->owner;
        void *anim = owner->moves[self->kind].anim;
        char *model = owner->model;

        FUN_001d9220(self);
        {
            Obj *o = VC(Obj *, self->owner, 35);
            VE *e = &o->vt[6];
            char *t = (char *)o + e->delta;
            Owner *w = self->owner;
            V3 zero;

            v3_zero(&zero);
            ((void (*)(void *, void *, V3 *))e->fn)(t, w, &zero);
        }
        {
            Obj *o = VC(Obj *, self->owner, 35);
            VE *e = &o->vt[10];
            ((void (*)(void *, f32))e->fn)((char *)o + e->delta, -D_003F737C / 60.0f);
        }
        self->start = D_003F736C;
        self->end = D_003F736C + FUN_001085f8(anim);
        FUN_00106a88(0.1f, model, anim, 0x806);
        switch (self->kind) { case 0x12: self->state = 3; break; default: self->state = 4; break; }
    }
}
