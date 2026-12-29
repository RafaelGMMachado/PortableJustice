/* FUN_002e2510: atualizacao por quadro de um personagem com maquina de estados (0..7).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Obj { char *vt; };
struct H { void *p; s32 pad[2]; };
struct Pair { s32 v[2]; };
struct Self {
    char *vt;               /* 0x000 */
    char p4[0x484];
    u32 state;              /* 0x488 */
    char p48C[4];
    s32 f490;               /* 0x490 */
    char p494[0xC];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[4];
    s32 f4DC;               /* 0x4DC */
    char p4E0[4];
    s32 f4E4;               /* 0x4E4 */
    char p4E8[0xE10];
    s32 f12F8;              /* 0x12F8 */
};
struct Info { char p0[0x3DC]; s32 f3DC; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVV)(void *, void *, V3 *);
typedef void (*PFVI)(void *, void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }

extern void list_free_all(struct H *);
extern s64 actor_get_flags(void *);
extern void FUN_001a4038(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00259790(void *, s32, V3 *, V3 *);
extern void handle_set(struct H *, void *);
extern void *handle_target(void *);
extern void ScriptActor_v23(void *);
extern struct Info *FUN_002ca6c8(void *);
extern void FUN_002e29e0(void *);
extern void FUN_002e2a18(void *);
extern void FUN_002e2af8(void *);
extern void FUN_002e3048(void *);
extern void FUN_002e3128(void *);
extern void FUN_002e3418(void *);
extern void FUN_002e3588(void *);
extern void FUN_002e4830(void *);
extern void FUN_002e4890(void *);
extern void FUN_002e4ad8(void *);

extern s32 D_003F736C;
extern struct Pair D_003F9B60[];
extern char D_006CC0B8[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void h_init(struct H *h) { h->p = 0; }
static inline void h_set(struct H *h, void *x) { handle_set(h, x); }
static inline void *h_get(struct H *h) { return handle_target(h); }
static inline void h_free(struct H *h) { list_free_all(h); }
static inline s32 imod(s32 a, s32 b) { return a % b; }

#define VCALL_I(o, n) { \
    char *t_ = vget(vget(o, 0x120), 0x38); \
    struct VE *e_ = VENT(t_, 0x30); \
    ((PFVI)e_->f)(t_ + e_->d, o, n); \
}

void boss_FlyingHead_v23(struct Self *self)
{
    V3 zero;
    struct H h;

    v3_set(&zero, 0.0f, 0.0f, 0.0f);
    {
        char *t = vget(self, 0x118);
        struct VE *e = VENT(t, 0x30);

        ((PFVV)e->f)(t + e->d, self, &zero);
    }
    self->f4D4 = 0;
    self->f4DC = 0;
    self->f4E4 = 0;
    {
        void *x = vget(vget(vget(vget(self, 0x120), 0x48), 0x30), 0x30);

        h_init(&h);
        h_set(&h, handle_target(x));
    }
    if (self->state != 6) {
        if (FUN_002ca6c8(self)->f3DC) {
            if (!(vint(vget(vget(self, 0x120), 0x38), 0x40) & 2))
                VCALL_I(self, 2)
        } else {
            if ((vint(vget(vget(self, 0x120), 0x38), 0x40) ^ 1) & 1)
                VCALL_I(self, 1)
        }
    } else {
        if ((vint(vget(vget(self, 0x120), 0x38), 0x40) ^ 1) & 1)
            VCALL_I(self, 1)
    }
    if ((actor_get_flags(h_get(&h)) & 0x800000) && self->state != 0) {
        s32 k = -1;

        if (self->f12F8 != k) {
            FUN_001a4038(self->f12F8);
            self->f12F8 = k;
        }
        FUN_002e29e0(self);
    }
    if ((actor_get_flags(self) & 0x800000) && (u32)(self->state - 6) >= 2)
        FUN_002e4830(self);
    ScriptActor_v23(self);
    self->f490++;
    switch (self->state) {
    case 0:
        FUN_002e2a18(self);
        break;
    case 1:
        FUN_002e2af8(self);
        break;
    case 2:
        FUN_002e3048(self);
        break;
    case 3:
        FUN_002e3128(self);
        break;
    case 4:
        FUN_002e3418(self);
        break;
    case 5:
        FUN_002e3588(self);
        break;
    case 6:
        FUN_002e4890(self);
        break;
    case 7:
        FUN_002e4ad8(self);
        break;
    }
    if ((u32)(self->state - 6) >= 2 && imod(D_003F736C, 4) == 0) {
        struct Pair ids = D_003F9B60[0];
        s32 i;

        for (i = 0; i < 2; i++) {
            V3 a;
            V3 b;
            s32 id = ids.v[i];

            v3_set(&a, 0.0f, 0.0f, 0.0f);
            v3_set(&b, 0.0f, 0.0f, 0.0f);
            FUN_00259790(self, id, &a, &b);
            v3_scale(&b, 40.0f);
            particle_add(D_006CC0B8, &a, &b, 0.0f);
        }
    }
    self->f4A0 = 0;
    h_free(&h);
}
