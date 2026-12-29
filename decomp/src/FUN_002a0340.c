/* FUN_002a0340: construtor do gerador (mesma classe de FUN_002a09e0); le os parametros da
 * configuracao e mede um filhote temporario para obter o raio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct State {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 shape : 3;
    u32 frames : 12;
    u32 pad : 14;
    u16 count;              /* +0x04 */
    u16 mode;               /* +0x06 */
    u32 wave : 3;           /* +0x08 */
    u32 timer : 12;
    u32 pad2 : 17;
} State;

typedef struct Obj {
    struct VE *vt;          /* 0x00 */
    char p4[0x3C];
    u64 id;                 /* 0x40 */
    char p48[0x10];
    State s;                /* 0x58 */
    f32 radius;             /* 0x64 */
    s32 head;               /* 0x68 */
    s32 tail;               /* 0x6C */
    char *name;             /* 0x70 */
    char *type;             /* 0x74 */
} Obj;

typedef f32 (*FloatFn)(void *);
typedef void (*DtorFn)(void *, s32);

extern struct VE D_003BFD68[];
extern char D_003F98C8[];
extern char D_003F98D0[];
extern char D_003F98D8[];
extern char D_003E5290[];
extern char D_003E52A0[];
extern char D_003E52B0[];
extern char D_003E52C0[];
extern char D_003E52D0[];
extern char D_003E52E0[];

extern void GameObject_construct_00188550(void *self, char *name, V3 *pos, void *cfg);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern s16 FUN_00185330(void *cfg, const char *key, s32 def);
extern f32 FUN_00185458(void *cfg, const char *key, s32 def);
extern char *FUN_00185588(void *cfg, const char *key, s32 def);
extern u32 lib_fixunssfsi(f32 v);
extern void GameObject_v6(void *o, f32 v);
extern void *FUN_001846f0(char *type, V3 *pos, s16 seed, s32 a3);
extern void FUN_00181d58(void *o);

static inline void state_init(State *s)
{
    s->b0 = 1;
    s->b1 = 0;
    s->b2 = 0;
    s->shape = 5;
    s->frames = 120;
    s->count = 0;
    s->wave = 0;
    s->timer = 0;
}

Obj *Spawner_construct(Obj *self, V3 *pos, void *cfg)
{
    void *child;

    {
        V3 p = *pos;

        GameObject_construct_00188550(self, D_003F98C8, &p, cfg);
    }
    self->vt = D_003BFD68;
    state_init(&self->s);
    self->head = 0;
    self->tail = 0;
    self->name = 0;
    self->type = 0;
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8000 << 22) | 0x200));
    self->s.b0 = FUN_00185330(cfg, D_003E5290, 0);
    self->s.b1 = FUN_00185330(cfg, D_003E52A0, 0);
    self->s.shape = FUN_00185330(cfg, D_003E52B0, 0);
    self->s.mode = FUN_00185330(cfg, D_003E52C0, 0);
    self->s.frames = lib_fixunssfsi(FUN_00185458(cfg, D_003F98D0, 0) * 60.0f);
    GameObject_v6(self, FUN_00185458(cfg, D_003E52D0, 0) * 12.0f);
    self->name = FUN_00185588(cfg, D_003F98D8, 0);
    self->type = FUN_00185588(cfg, D_003E52E0, 0);
    {
        V3 at = *pos;
        struct VE *e;

        child = FUN_001846f0(self->type, &at, 0, 0);
        e = &(*(struct VE **)child)[5];
        self->radius = ((FloatFn)e->f)((char *)child + e->d) + 6.0f;
        if (child != 0) {
            e = &(*(struct VE **)child)[21];
            ((DtorFn)e->f)((char *)child + e->d, 3);
        }
    }
    FUN_00181d58(self);
    return self;
}
