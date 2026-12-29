/* FUN_0030c700: atualiza um emissor: registra no pai, toca o som no fim da contagem,
 * emite particulas nos pontos do modelo e avisa o componente. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Parent {
    char pad0[0xF8];
    void *slot[1]; /* 0xF8 */
} Parent;
typedef struct Self {
    VEnt *vt;
    char pad4[0x54];
    s32 anim;       /* 0x58 */
    char pad5C[0x38];
    Parent *parent; /* 0x94 */
    s32 pad98;
    s32 quiet;      /* 0x9C */
    s32 started;    /* 0xA0 */
    s8 index;       /* 0xA4 */
    char padA5[3];
    s32 timer;      /* 0xA8 */
    s32 off;        /* 0xAC */
} Self;
typedef struct Name { char s[10]; } Name;
typedef struct Sound { Obj *obj; s32 pad[3]; } Sound;
typedef struct Msg {
    void *src; /* 0x00 */
    f32 k;     /* 0x04 */
    V3 dir;    /* 0x08 */
    s16 a;     /* 0x14 */
    s32 b;     /* 0x18 */
} Msg;

extern Name D_003EA788;
extern s32 D_003F736C;
extern s32 D_003F7EA8;
extern char D_006CDEE0[];
extern char D_006CDF38[];
extern char D_006CDF90[];
extern char D_006CDFE8[];
extern V3 D_004D5838;

extern Parent *FUN_0030be48(void);
extern void *StandardModel_v2(void *);
extern s32 FUN_00180d48(void *);
extern void FUN_00184030(Name *, Sound *, s32);
extern s32 FUN_001c5090(V3 *, f32);
extern void FUN_00180f88(void *model, s32 a1, V3 *a2, void *a3, s32 i, V3 *out, V3 *out2, s32 t3, f32 k);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vcallf(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, void *src, f32 k) {
    m->src = src;
    m->k = k;
    v3_set(&m->dir, 0.0f, 0.0f, 0.0f);
    m->a = 0;
    m->b = 0;
}

void boss_WMLeaderFusionGeneratorTrigger_v23(Self *self) {
    void *model;
    s32 count;
    s32 i;

    if (self->started == 0) {
        self->parent = FUN_0030be48();
        self->parent->slot[self->index] = self;
        self->started = 1;
    }
    count = 0;
    model = StandardModel_v2(&self->anim);
    if (model != 0) {
        count = FUN_00180d48(model);
    }
    if (self->timer > 0) {
        if (--self->timer == 0) {
            if (self->off == 0) {
                Name name = D_003EA788;
                Sound snd;
                VEnt *e;

                name.s[8] = (u8)self->index + 0x30;
                FUN_00184030(&name, &snd, 2);
                e = &snd.obj->vt[34];
                ((void (*)(void *, s32))e->fn)((char *)snd.obj + e->delta, 0);
            }
        }
    }
    if (self->off == 0) {
        V3 pos;

        pos = *(V3 *)vcall(self, 1);
        pos.z += vcallf(self, 7) * 0.5f;
        if (FUN_001c5090(&pos, -60.0f) == 0) {
            i = 0;
            pos.z -= vcallf(self, 7) * 0.5f;
            D_003F7EA8 = 0;
            for (; i < count; i++) {
                V3 p;
                V3 q;
                V3 r;

                v3_set(&p, 0.0f, 0.0f, 0.0f);
                q = *(V3 *)vcall(self, 1);
                FUN_00180f88(model, 0, &q, vcall(self, 3), i, &p, &r, 0, 1.0f);
                if (self->timer > 0) {
                    particle_add(D_006CDF38, &p, &D_004D5838, 0.0f);
                } else if (self->quiet == 0) {
                    particle_add(D_006CDEE0, &p, &D_004D5838, 0.0f);
                } else if (!(D_003F736C & 1)) {
                    particle_add(D_006CDF90, &p, &D_004D5838, 0.0f);
                }
                particle_add(D_006CDFE8, &p, &D_004D5838, 0.0f);
            }
            D_003F7EA8 = 1;
        }
    }
    {
        Msg msg;
        Obj *o;
        VEnt *e;

        msg_init(&msg, self, 1.0f);
        o = (Obj *)vcall(self, 42);
        e = &o->vt[8];
        ((void (*)(void *, Msg *))e->fn)((char *)o + e->delta, &msg);
    }
}
