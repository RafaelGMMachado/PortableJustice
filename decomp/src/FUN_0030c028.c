/* FUN_0030c028: atualizacao por quadro de um chefe: recarrega o efeito, troca as fases e reativa os quatro
 * emissores (hipotese). */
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

typedef struct Part {
    s32 p0;
    s32 p4;
    VEnt *vt;                   /* 0x08 */
} Part;

typedef struct Emitter {
    char pad0[0x9C];
    s32 timer;                  /* 0x9C */
    char padA0[8];
    s32 color;                  /* 0xA8 */
    s32 looping;                /* 0xAC */
} Emitter;

typedef struct Self {
    VEnt *vt;                   /* 0x000 */
    char pad4[0xF4];
    Emitter *emitters[4];       /* 0x0F8 */
    f32 speed;                  /* 0x108 */
    f32 scale;                  /* 0x10C */
    u32 phase;                  /* 0x110 */
    char pad114[4];
    s64 start;                  /* 0x118 */
    s32 cooldown;               /* 0x120 */
    s32 hits;                   /* 0x124 */
    s32 effect;                 /* 0x128 */
    char sound[0x44];           /* 0x12C */
    s32 fade;                   /* 0x170 */
} Self;

typedef struct Msg {
    void *source;
    f32 scale;
    s32 p8;
    s32 pC;
    s32 p10;
    s16 p14;
    s32 p18;
} Msg;

typedef V3 *(*PosFn)(void *self);
typedef Obj *(*GetFn)(void *self);
typedef void (*SendFn)(void *self, Msg *m);
typedef Part *(*FindFn)(void *self, s32 id);
typedef s32 (*AddFn)(void *self, Part *p);
typedef void (*StateFn)(void *self, s32 v);

extern char D_003EA6A8[];
extern char D_003EA710[];
extern char D_003EA728[];
extern char D_003EA738[];
extern char D_003EA750[];
extern s32 D_003FBB98;
extern s32 D_003F786C[];
asm(".extern D_003F736C, 16");
extern union { s32 v; } D_003F736C;
asm(".extern D_003F9D98, 16");
extern s32 D_003F9D98;
asm(".extern D_003FBE54, 16");
extern const s32 D_003FBE54;
asm(".extern D_003FBE58, 16");
extern s32 D_003FBE58;

extern void *lump_get_entry(const char *a, const char *b, s32 c);
extern s32 FUN_001a4640(void *bank, V3 *pos, f32 volume);
extern void FUN_001a36b8(s32 id);
extern void FUN_001a5bd0(void *sound);
extern void *handle_target(void *handle);
extern u32 actor_get_flags(void *h);
extern void FUN_0030be50(Self *self, s32 v);
extern void Zappo_v23(Self *self);
extern void FUN_002a40e0(s32 mgr, const char *name, s32 flags);
extern s32 boss_EffectSuperNova_type(void);
extern void *FUN_0017b380(s32 size);
extern Part *boss_EffectSuperNova_construct(void *mem, Self *owner, f32 t);
extern void FUN_001a5a88(const char *a, const char *b, Self *self, f32 volume);

#define VTHIS(o, n) ((char *)(o) + (o)->vt[n].delta)
#define VFN(T, o, n) ((T)(o)->vt[n].fn)

static inline s32 attach(Obj *o, Part *p)
{
    return VFN(AddFn, o, 2)(VTHIS(o, 2), p);
}

static inline void msg_init(Msg *m, void *source)
{
    m->source = source;
    m->scale = 1.0f;
    m->p8 = 0;
    m->pC = 0;
    m->p10 = 0;
    m->p14 = 0;
    m->p18 = 0;
}

void boss_WMLeaderFusionGenerator_v23(Self *self)
{
    if (self->effect == -1) {
        void *bank = lump_get_entry(D_003EA6A8, D_003EA710, 1);
        V3 pos = *VFN(PosFn, self, 1)(VTHIS(self, 1));

        self->effect = FUN_001a4640(bank, &pos, 1.0f);
        FUN_001a36b8(self->effect);
    }
    if (self->fade >= 0) {
        if (--self->fade == -1)
            FUN_001a5bd0(self->sound);
    }
    if (self->cooldown > 0) {
        if (--self->cooldown == 0 && D_003FBB98 != 0 &&
            !(actor_get_flags(handle_target(&D_003FBB98)) & 0x800000))
            FUN_0030be50(self, 1);
    }
    Zappo_v23(self);
    if (D_003F786C[0] == 0) {
        Msg m;
        Obj *body;

        msg_init(&m, self);
        body = VFN(GetFn, self, 42)(VTHIS(self, 42));
        VFN(SendFn, body, 8)(VTHIS(body, 8), &m);
    }
    switch (self->phase) {
    case 0:
        self->speed = 0.0f;
        self->scale = 1.0f;
        break;
    case 1:
        self->speed = 0.1f;
        self->scale = 1.5f;
        break;
    case 2:
        self->speed = 0.2f;
        self->scale = 2.0f;
        break;
    case 3:
        self->speed = 0.4f;
        self->scale = 2.5f;
        break;
    case 4: {
        s32 t;
        s32 mid;
        s32 late;

        self->speed = 0.7f;
        self->scale = 5.0f;
        t = self->start + 1;
        mid = t + 0x78;
        late = t + 0x96;
        if (D_003F736C.v == t) {
            FUN_002a40e0(D_003F9D98, D_003EA728, 0x1004);
        } else if (D_003F736C.v == mid) {
            Part *part = 0;
            Obj *body;
            VEnt *e;
            char *p;

            body = VFN(GetFn, self, 42)(VTHIS(self, 42));
            e = &body->vt[4];
            p = (char *)body + e->delta;
            if (!((FindFn)e->fn)(p, boss_EffectSuperNova_type())) {
                part = boss_EffectSuperNova_construct(FUN_0017b380(0x1C), self, 2.0f / 3.0f);
                if (attach(VFN(GetFn, self, 42)(VTHIS(self, 42)), part))
                    goto done;
            }
            if (part)
                VFN(StateFn, part, 21)(VTHIS(part, 21), 3);
done:
            self->cooldown = D_003FBE58;
            FUN_0030be50(self, 0);
            FUN_001a5a88(D_003EA6A8, D_003EA738, self, 1.0f);
        } else if (mid < D_003F736C.v) {
            self->speed = 0.0f;
            self->scale = 1.0f;
            if (D_003F736C.v >= late) {
                s32 i;

                FUN_002a40e0(D_003F9D98, D_003EA750, 0x1004);
                self->phase = 0;
                self->start = D_003F736C.v;
                for (i = 0; i < 4; i++) {
                    self->emitters[i]->timer = 0;
                    self->emitters[i]->color = D_003FBE54;
                    if (self->hits >= 3)
                        self->emitters[i]->looping = 1;
                }
            }
        }
        break;
    }
    }
}
