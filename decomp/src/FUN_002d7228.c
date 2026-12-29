/* FUN_002d7228: construtor de um efeito/objeto: copia a posicao, inicializa membros, le a escala
 * das propriedades quando o tipo pede e dispara a animacao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFP)(void *);

typedef struct Entry {
    char *anim;             /* 0x00 */
    s32 f4;
    f32 f8;                 /* 0x08 */
    s32 fC;
    f32 f10;                /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    s16 f1C;                /* 0x1C */
    s16 f1E;
} Entry;

typedef struct Anim {
    s32 f0;                 /* 0x160 */
    u8 f4;                  /* 0x164 */
    u8 f5;                  /* 0x165 */
    s16 f6;
    Entry e[1];             /* 0x168 */
} Anim;

typedef struct Obj {
    const void *vt;         /* 0x00 */
    s32 f4;
    f32 f8;                 /* 0x08 */
    char padC[0x10C];
    f32 m[12];              /* 0x118 */
    V3 v148;                /* 0x148 */
    V3 scale;               /* 0x154 */
    Anim anim;              /* 0x160 */
    f32 f188;               /* 0x188 */
    s32 f18C;               /* 0x18C */
    s32 f190;               /* 0x190 */
    void *child;            /* 0x194 */
    s32 f198;               /* 0x198 */
} Obj;

extern char D_003C4048[];
extern char D_003F9B10[];
extern char D_003F9B18[];
extern char D_003F9B20[];
extern char D_003F9B28[];
extern char D_003E7408[];
extern char D_003E7418[];
extern char D_003E7428[];
extern char D_003E7440[];
extern char D_003E7450[];
extern void Breakable_construct(void *, void *, V3 *, void *);
extern void *lib_memset(void *, s32, s32);
extern char *FUN_00185588(void *, char *, s32);
extern s32 lib_strcasecmp(char *, char *);
extern f32 FUN_00185458(void *, char *, s32);
extern void lump_get(char *);
extern void *FUN_001846f0(char *, V3 *, s32, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00106570(Anim *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00259510(void *, f32 *);
extern void FUN_00181338(void *, f32 *, s32, V3 *, f32, V3 *);
extern void GameObject_v6(void *, f32);
extern void FUN_00181ce8(void *);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

static inline void v3zero(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static inline void anim_init(Anim *a)
{
    Entry *e;
    s32 n;

    a->f0 = 0;
    e = a->e;
    n = 0;
    do {
        e->anim = 0;
        e->f4 = 0;
        e->f1C = 0;
        e++;
    } while (--n != -1);
    a->f5 = 1;
}

Obj *boss_SparkPlug_construct(Obj *self, void *a1, V3 *pos, void *props)
{
    V3 p;
    V3 *pp = &p;
    char *kind;

    *pp = *pos;
    Breakable_construct(self, a1, pp, props);
    self->vt = D_003C4048;
    lib_memset(self->m, 0, sizeof(self->m));
    v3zero(&self->v148);
    v3zero(&self->scale);
    anim_init(&self->anim);
    self->f18C = 0;
    self->f198 = 0;
    self->f188 = 1.0f;
    self->f190 = 1;
    kind = FUN_00185588(props, D_003F9B10, 0);
    if (kind && lib_strcasecmp(kind, D_003E7408) == 0) {
        self->f190 = 0;
        self->scale.x = FUN_00185458(props, D_003F9B18, 0);
        self->scale.y = FUN_00185458(props, D_003F9B20, 0);
        self->scale.z = FUN_00185458(props, D_003F9B28, 0);
    }
    lump_get(D_003E7418);
    self->child = FUN_001846f0(D_003E7428, pp, 0, 0);
    FUN_00188fd0(self->child, actor_get_flags(self->child) | 0x04001200);
    FUN_00106570(&self->anim);
    self->anim.e[0].f8 = 1.0f;
    self->anim.e[0].f10 = 1.0f;
    self->anim.e[0].f1C = 0x1205;
    self->anim.e[0].anim = lump_get_entry(D_003E7440, D_003E7450, 1);
    self->anim.e[0].f18 = 0;
    self->anim.f4 = 1;
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x9000 << 24) | 0x1000));
    FUN_00259510(self, self->m);
    {
        V3 q;

        FUN_00181338(vget((char *)self + 0x60, 0x10), self->m, 0, &self->v148, 1.0f, &q);
    }
    GameObject_v6(self, self->f8 + self->f8);
    FUN_00181ce8(self);
    return self;
}
