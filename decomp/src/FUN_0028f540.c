/* FUN_0028f540: construtor derivado de FUN_0027e0d8 (efeito com som no ator). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct VT0 { s16 off; s16 pad; void *ti; };
typedef void *(*PFP)(void *);
typedef s64 (*PFL)(void *);
typedef struct Target { char pad0[0xC8]; s32 fC8; } Target;

typedef struct Sub18 {
    s32 f0;                 /* 0x00 */
    s32 f4;                 /* 0x04 */
    f32 m[12];              /* 0x08 */
} Sub18;

typedef struct Obj {
    char *actor;            /* 0x00 */
    s32 f4;
    u32 flags;              /* 0x08 */
    s32 fC;
    const void *vt;         /* 0x10 */
    f32 f14;                /* 0x14 */
    s32 f18;                /* 0x18 */
    Sub18 sub;              /* 0x1C */
} Obj;

typedef struct Full {
    Obj o;
    s32 f50;                /* 0x54 */
    s32 sound;              /* 0x58 */
} Full;

extern char D_003BEF28[];
extern char D_003E4608[];
extern char *D_003F9824;
#ifdef __mips__
asm(".extern D_003F9824, 4");
#endif
extern void ProjectileEffect_construct(void *, char *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub18 *, V3 *, V3 *);
extern s32 FUN_001367a0(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void FUN_0017d850(void *, s64, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, char *, f32);
extern Target *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void ActorProjectile_type(void);
extern void GameObject_type(void);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s64 vmask(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFL)e->f)((char *)o + e->d); }

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 *imax(s32 *a, s32 *b)
{
    return *a < *b ? b : a;
}

static inline Target *dcast(char *p)
{
    struct VT0 *vt;

    if (p) {
        vt = *(struct VT0 **)p;
        return lib_dynamic_cast(vt->ti, (void *)ActorProjectile_type, 1, p + vt->off, (void *)GameObject_type, p);
    }
    return 0;
}

Full *ShockArrowEffect_construct(Full *self, char *actor, s32 a2)
{
    ProjectileEffect_construct(self, actor, a2);
    {
        Sub18 *s = &self->o.sub;
        const void *vt = D_003BEF28;

        self->o.f14 = 1.0f;
        s->f0 = 0;
        self->o.vt = vt;
        s->f4 = 0;
#ifdef __mips__
        /* mantem vt vivo depois do store: so muda o desempate do sched1, nao gera instrucao */
        asm("" : "=m"(s->m[0]) : "r"(vt), "m"(s->f0) : "$6");
#endif
        lib_memset(s->m, 0, sizeof(s->m));
    }
    {
        V3 pos, dir;

        v3set(&pos, 0.0f, 0.0f, 0.0f);
        v3set(&dir, 0.0f, 1.0f, 0.0f);
        FUN_00383760(&self->o.sub, &pos, &dir);
    }
    self->f50 = 0;
    self->sound = -1;
    FUN_001367a0(actor, -1, 3, 500, 0x46, 0xFF, 0x28, 0x3C, 0.15f, 2.0f, 0.1f);
    self->o.flags |= 0x10;
    if (vget(vget(self->o.actor, 0x138), 0x10) != 0) {
        s32 x0, y0, z0, x1, y1, z1;
        void *model = vget(vget(self->o.actor, 0x138), 0x10);
        s32 w, h, d;

        FUN_0017d850(model, vmask(vget(self->o.actor, 0x138), 0x30), &x0, &y0, &z0, &x1, &y1, &z1);
        w = x1 - x0;
        h = y1 - y0;
        d = z1 - z0;
        self->f50 = *imax(&w, imax(&h, &d)) - 3;
    }
    self->sound = FUN_001a43f8(lump_get_entry(D_003E4608, D_003F9824, 1), actor, 1.0f);
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    dcast(actor)->fC8 = 1;
    return self;
}
