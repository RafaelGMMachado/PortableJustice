/* FUN_00222b70: estado 0 do SpellMirrorImage: animacao de conjuracao, luz temporaria (nivel 2) e, no fim, a
   posicao inicial das copias. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8CC8, 4");
asm(".extern D_003F8CCC, 4");
asm(".extern D_003F8CD0, 4");
asm(".extern D_003F8CD4, 4");
asm(".extern D_003F8CD8, 4");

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

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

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

extern s32 D_003F736C;
extern char *D_003F8CC8, *D_003F8CCC, *D_003F8CD0, *D_003F8CD4;
extern struct { char *s; } D_003F8CD8;
extern char D_003DD620[], D_003DD630[], D_003DD640[];

extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern void *FUN_0017b380(s32);
extern void *GlowingShaft_construct(void *, V3 *, s32, s32, s32, s32, s32, char *, char *, char *, s32);
extern void handle_set(Handle *, void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);

void FUN_00222b70(Spell *self)
{
    V3 t;
    s32 i;

    if (!self->time) {
        self->time = D_003F736C + FUN_001f4ba0(self->obj, D_003F8CCC, D_003F8CC8, 1, 0x802, &self->act, 0.02f);
        if (get_level(self) >= 2) {
            void *m = FUN_0017b380(0x70);

            t = *o_pos(self->obj);
            handle_set(&self->h, GlowingShaft_construct(m, &t, 120, 128, 128, 128, 180, D_003DD620, D_003DD630,
                                                D_003DD640, 0));
        }
    }
    if (D_003F736C >= self->time - 1) {
        for (i = 0; i < self->n; i++)
            self->pos[i] = *o_pos(self->obj);
        self->time = D_003F736C + FUN_001f4ba0(self->obj, D_003F8CD4, D_003F8CD0, 1, 0x803, &self->act, 0.02f);
        FUN_001a43f8(lump_get_entry(*self->obj->names, D_003F8CD8.s, 1), self->obj, 1.0f);
        self->state = 1;
    }
}
