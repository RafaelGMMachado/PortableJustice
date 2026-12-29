/* SpellWhirlwind: solta todos os alvos, devolvendo as flags de cada um. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_0022bf70(Whirl *, Obj *);
extern Obj *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s32 FUN_00163408(f32, f32, Obj *, Owner *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001acd30(Obj *, Owner *, void *);

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
static inline Obj *v_obj(Obj *o, s32 i) { VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(Obj *o, s32 i) { VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(Obj *o, s32 i) { VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline void v_set(Obj *o, s32 i, void *a, s32 b)
{
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}

static inline s32 hval(Handle *h) { return h->p != 0; }
void spell_whirlwind_release(Whirl *self)
{
    s32 i;

    for (i = 0; hval(&self->target[i]); i++) {
        Obj *o = handle_target(&self->target[i]);

        if (FUN_0022bf70(self, o)) {
            FUN_00188fd0(o, self->flags[i]);
            v_set(v_obj(v_obj(o, 36), 7), 7, o, 8);
            if (actor_get_flags(o) & ((s64)0x8000 << 18))
                FUN_00163408(500.0f, 500.0f, o, self->owner, 0x40000020, 0, 0, 0, 0);
            else
                FUN_001acd30(o, self->owner, self->hero->data);
            handle_set(&self->target[i], 0);
        }
    }
}
