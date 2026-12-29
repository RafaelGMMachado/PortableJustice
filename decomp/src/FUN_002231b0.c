/* FUN_002231b0: estado 2 do SpellMirrorImage: cria cada copia no seu lugar, com a vida do poder, e liga nela o
   modificador que a desfaz. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct Star {
    V3 pos;                 /* 0x00 */
    void *tex;              /* 0x0C */
    f32 dz;                 /* 0x10 */
} Star;

/* SpellMirrorImage (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x004 */
    s32 level;              /* 0x008 */
    Def *def;               /* 0x00C */
    Owner *obj;             /* 0x010 */
    char p14[0x24 - 0x14];
    s32 f24;                /* 0x024 */
    s32 f28;
    VE *vt;                 /* 0x02C */
    s32 state;              /* 0x030 */
    s32 time;               /* 0x034 */
    V3 pos[4];              /* 0x038: lugar de cada copia */
    s32 n;                  /* 0x068 */
    Star star[10];          /* 0x06C */
    Handle h;               /* 0x134 */
    void *model;            /* 0x138 */
    void *anim;             /* 0x13C */
    void *act;              /* 0x140 */
} Spell;

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline void *o_120(void *o) { VE *e = VENT(o, 0x120); return ((PFP)e->f)((char *)o + e->d); }

static inline void *o_148(void *o) { VE *e = VENT(o, 0x148); return ((PFP)e->f)((char *)o + e->d); }

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Spell *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

#define VALUE(s, stat) power_value(&(s)->def->info, stat, D_003A9DE8[(u8)get_level(s)])

static inline s32 irand(Spell *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Spell *r) { return irand(r) * (1.0f / 65536.0f); }

extern char D_003D8ED0[], D_003D8EB0[], D_003F8CE8[];

extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern void list_free_all(Handle *);
extern f32 FUN_0019f790(Spell *);
extern void *FUN_001846f0(char *, V3 *, s16, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_001f31e8(void *, f32, f32);

static inline void *m_38(void *o) { VE *e = VENT(o, 0x38); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 m_28(void *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 m_48(void *o) { VE *e = VENT(o, 0x48); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline void m_40(void *o, f32 x) { VE *e = VENT(o, 0x40); ((void (*)(void *, f32))e->f)((char *)o + e->d, x); }

void FUN_002231b0(Spell *self)
{
    union { Handle h; s32 w[3]; } u; /* a uniao so garante o lugar na pilha */
    f32 dur, life, x;
    s32 i;

    u.h.p = 0;
    handle_set(&u.h, 0);
    dur = VALUE(self, D_003D8ED0);
    life = VALUE(self, D_003D8EB0);
    x = FUN_0019f790(self);
    for (i = 0; i < self->n; i++) {
        V3 pos;

        pos = self->pos[i];
        handle_set(&u.h, FUN_001846f0(D_003F8CE8, &pos, o_yaw(self->obj) + 0x4000, 0));
        FUN_00188fd0(handle_target(&u.h), actor_get_flags(handle_target(&u.h)) & ~((s64)0x1E << 32));
        FUN_00188fd0(handle_target(&u.h), actor_get_flags(handle_target(&u.h)) | (((s64)0x8000 << 20) | 0x10));
        m_40(o_148(handle_target(&u.h)), life);
        {
            void *o = o_148(handle_target(&u.h));
            VE *e = VENT(o, 0x50);

            ((void (*)(void *, f32))e->f)((char *)o + e->d, m_48(o_148(handle_target(&u.h))));
        }
        {
            void *o = handle_target(&u.h);
            VE *e = VENT(o, 0x30);

            ((void (*)(void *, f32))e->f)((char *)o + e->d, m_28(self->obj));
        }
        if (self->obj->f3DC) {
            void *o = m_38(o_120(handle_target(&u.h)));
            VE *e = VENT(o, 0x30);

            ((void (*)(void *, void *, s32))e->f)((char *)o + e->d, handle_target(&u.h), 2);
        }
        FUN_001f31e8(handle_target(&u.h), dur, x);
        dur += frand(self) * 0.25f;
    }
    {
        VE *e = &self->vt[2];

        ((void (*)(void *))e->f)((char *)self + e->d);
    }
    list_free_all(&u.h);
}
