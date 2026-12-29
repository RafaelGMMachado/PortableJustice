/* FUN_00243688 (SpellGothamGirl): construtor: animação, tempos dos golpes lidos do banco de dados, som e velocidade. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F9070, 4");

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* golpe da animação: quando acontece e o osso atingido */
typedef struct Hit { f32 time; s32 bone; } Hit;

typedef struct SpellGothamGirl {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    Hit hit[6];             /* 0x30 */
    s32 count;              /* 0x60 */
    s32 cur;                /* 0x64 */
    s32 end;                /* 0x68 */
    void *anim;             /* 0x6C */
    s32 ev;                 /* 0x70 */
} SpellGothamGirl;

typedef SpellGothamGirl Self;

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

extern char *D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);

/* Valor do poder no nível atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);

/* chave de consulta ao banco de dados */
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct Db { VE *vt; } Db;
typedef struct Player { s32 character; char p04[0xB4]; } Player;
typedef struct Clock { s32 t; } Clock;

typedef s32 (*FindFn)(void *, Key *, Key *, Key *);
typedef char *(*StringFn)(void *, Key *, Key *, Key *);

extern Db *D_003F7540;
extern Clock D_003F736C;
extern Player D_006C2D60[];
extern VE D_003BB6C8[];
extern char *D_003A9E88[];
extern u16 D_003F9080[];
extern char D_003F8970[];
extern char D_003E0120[];
extern struct { char *s; } D_003F9070;

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void *lib_memset(void *, s32, s32);
extern char *FUN_001c0498(s32);
extern char *lib_strcat(char *, char *);
extern void gads_manager_create(void);
extern void string_key_make(Key *, char *);
extern signed char FUN_001cdbb8(s16 *, char *);
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_00243560(Self *);
extern void FUN_00243ed8(Self *);

static inline Db *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline char *read_string(char *name, char *field, char *table)
{
    Db *db = get_db();
    VE *e = &db->vt[12];
    void *obj = (char *)db + e->d;
    Key k[3];

    string_key_make(&k[0], name);
    string_key_make(&k[1], field);
    string_key_make(&k[2], table);
    return ((StringFn)e->f)(obj, &k[0], &k[1], &k[2]);
}

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

Self *SpellGothamGirl_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    s32 i;
    char buf[0x10];
    s16 times[8];
    Key keys[3];

    Spell_construct(self, lvl, o, def, 1);
    self->count = 0;
    self->cur = 0;
    self->vt = D_003BB6C8;
    self->end = 0;
    self->anim = 0;
    self->ev = 0;
    self->end = D_003F736C.t + FUN_001f4ba0(o, 0, D_003A9E88[level(self) - 1], 0, 0x802, &self->anim, 0.1f);
    {
        char *name = D_003A9E88[level(self) - 1];

        lib_memset(buf, 0, 0x10);
        *(u16 *)buf = D_003F9080[0];
        buf[2] = ((u8 *)D_003F9080)[2];
        lib_strcat(buf, FUN_001c0498(D_006C2D60[o->slot].character));
        {
            s32 found;
            Db *db = get_db();
            VE *e = &db->vt[15];
            void *obj = (char *)db + e->d;

            string_key_make(&keys[0], buf);
            string_key_make(&keys[1], name);
            string_key_make(&keys[2], D_003E0120);
            found = ((FindFn)e->f)(obj, &keys[0], &keys[1], &keys[2]);
            if (found)
                self->count = FUN_001cdbb8(times, read_string(buf, name, D_003E0120));
        }
        for (i = 0; i < self->count; i++)
            self->hit[i].time = (f32)times[i] / 60.0f;
    }
    FUN_00243560(self);
    if (self->count != 0)
        self->ev = FUN_00108660(self->anim, 3, self->hit[self->cur].time);
    FUN_00243ed8(self);
    self->f18 = 7;
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9070.s, 1), self->o, 1.0f);
    {
        VE *e = &self->o->vt[42];
        Db *fx = ((Db *(*)(void *))e->f)((char *)self->o + e->d);
        VE *se = &fx->vt[14];
        void *obj = (char *)fx + se->d;

        ((void (*)(void *, f32))se->f)(obj, fmin_s(stat(self, D_003F8970), 2.0f));
    }
    return self;
}
