/* FUN_0012b7e8: EffectSteadyParticleStream, atualização por quadro: solta partículas dos ossos e, de tempos em tempos, acerta quem está no cone. Devolve 0 quando se destrói. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
typedef struct V3 {
    f32 x, y, z;
} V3;
/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VEnt *vt;
} Actor;
typedef struct Handle {
    Actor *p;
} Handle;
/* Emissor do jato: a vtable fica em +0x10. */
typedef struct Jet {
    u8 pad00[0x10];
    VEnt *vt;
} Jet;
/* Três ossos de onde sai o jato (negativo = sem uso). */
typedef struct Bones {
    s32 id[3];
} Bones;
/* EffectSteadyParticleStream */
typedef struct Stream {
    s32 f0;
    Handle owner; /* 0x04 */
    VEnt *vt;     /* 0x08 */
    Jet *jet;     /* 0x0C */
    s32 kind;     /* 0x10 */
    f32 radius;   /* 0x14 */
    s32 spread;   /* 0x18: meia abertura, em 1/91 de volta de 0x8000 */
    s32 period;   /* 0x1C: quadros entre emissões */
    s32 tick;     /* 0x20 */
    s32 left;     /* 0x24 */
    Bones bones;  /* 0x28 */
} Stream;

/* Personagem controlado por jogador. */
typedef struct Player {
    VEnt *vt;
    u8 pad004[0x364];
    s32 hero; /* 0x368 */
} Player;
typedef struct Hero {
    s32 id;
    u8 pad04[0xB4];
} Hero;

extern struct { s32 n; } D_003F736C;
/* Máscara de tipos aceitos pela busca de alvos. */
extern struct { s64 v; } D_003F7D88;
extern Hero D_006C2D60[];

extern void FUN_00259790(Actor *o, u32 bone, V3 *pos, V3 *dir);
extern s64 actor_get_flags(void *o);
extern void FUN_00182890(V3 *lo, V3 *hi, Actor **list, s32 max);
extern s32 FUN_00259378(Actor *o, V3 *pos, s16 yaw, s16 cone, f32 near, f32 far);
extern void *Power_EffectGLDome_type(void);
/* __dynamic_cast do g++ 2.95 e as funções de typeinfo */
extern void *lib_dynamic_cast(void *from, void *to, s32 pub, void *addr, void *sub, void *p);
extern void Player_type(void);
extern void GameObject_type(void);

#define VC(R, o, n) \
    ({ Actor *o_ = (Actor *)(o); ((R (*)(void *))o_->vt[n].f)((char *)o_ + o_->vt[n].d); })

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void jet_emit(Jet *j, V3 *pos, V3 *dir)
{
    VEnt *e = &j->vt[3];
    ((void (*)(void *, V3 *, V3 *))e->f)((char *)j + e->d, pos, dir);
}

static inline void jet_hit(Jet *j, Actor *from, Actor *to, s32 *a, s32 *b)
{
    VEnt *e = &j->vt[6];
    ((void (*)(void *, Actor *, Actor *, s32 *, s32 *))e->f)((char *)j + e->d, from, to, a, b);
}

static inline Player *to_player(Actor *o)
{
    if (o == 0) {
        return 0;
    }
    return lib_dynamic_cast(o->vt[0].f, Player_type, 1, (char *)o + o->vt[0].d, GameObject_type, o);
}

static inline s32 is_strong(Player *p)
{
    s32 id = D_006C2D60[p->hero].id;
    s32 r = 0;

    if (id == 5 || id == 7 || id == 8) {
        r = 1;
    }
    return r;
}

static inline s32 above(s32 a, s32 b)
{
    return a > b;
}

static inline void destroy(Stream *self)
{
    if (self) {
        VEnt *e = &self->vt[21];
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 EffectSteadyParticleStream_v2(Stream *self, Handle *owner)
{
    s16 yaw;
    s32 i;

    if (++self->tick < self->period) {
        return 1;
    }
    self->tick = 0;
    yaw = VC(s16, owner->p, 3);
    for (i = 0; i < 3; i++) {
        if (self->bones.id[i] >= 0) {
            V3 pos, dir;

            v3_set(&pos, 0.0f, 0.0f, 0.0f);
            v3_set(&dir, 0.0f, 0.0f, 0.0f);
            FUN_00259790(owner->p, self->bones.id[i], &pos, &dir);
            jet_emit(self->jet, &pos, &dir);
        }
    }
    self->left--;
    if (above(self->period, 10) || (D_003F736C.n % 15 == 0 && self->left < 0)) {
        s16 cone = self->spread * 91;
        V3 pos;
        Actor *list[48];
        V3 lo, hi;
        s32 a, b;
        s64 saved;
        s32 j;

        pos = *VC(V3 *, owner->p, 1);
        pos.z += VC(f32, owner->p, 7) * 0.5f;
        saved = D_003F7D88.v;
        D_003F7D88.v = (actor_get_flags(owner->p) & ((s64)0xF000 << 21)) | ((s64)0x9000 << 22) | 0x4200;
        v3_set(&lo, pos.x - self->radius, pos.y - self->radius, pos.z - self->radius);
        v3_set(&hi, pos.x + self->radius, pos.y + self->radius, pos.z + self->radius);
        FUN_00182890(&lo, &hi, list, 48);
        D_003F7D88.v = saved;
        for (j = 0; list[j]; j++) {
            if (FUN_00259378(list[j], &pos, yaw, cone, 0.0f, self->radius)) {
                if (actor_get_flags(list[j]) & 0x100000) {
                    Player *p = to_player(list[j]);

                    if (p && is_strong(p)) {
                        Actor *l = VC(Actor *, p, 42);
                        VEnt *e = &l->vt[4];
                        char *o = (char *)l + e->d;

                        if (((s32 (*)(void *, void *))e->f)(o, Power_EffectGLDome_type())) {
                            destroy(self);
                            return 0;
                        }
                    }
                }
                jet_hit(self->jet, owner->p, list[j], &a, &b);
            }
        }
    }
    return 1;
}
