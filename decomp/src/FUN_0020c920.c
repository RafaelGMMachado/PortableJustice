#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

/* Hypothesis: constructor of an attack/action object (0x7C bytes, base FUN_0019f2c8).
   Loads its animation and hit times, plays the voice and creates two effects.
   Names are hypotheses. */

/* g++ 2.95 virtual table entry: { delta, index, function }. */
struct VEnt { s16 delta; s16 index; void *fn; };
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };
struct V3 { f32 x, y, z; };

typedef s32 (*FindFn)(void *, struct Key *, struct Key *, struct Key *);
typedef char *(*StringFn)(void *, struct Key *, struct Key *, struct Key *);
typedef struct V3 *(*PosFn)(void *);
typedef void *(*FxFn)(void *);
typedef void (*ScaleFn)(void *, f32);

struct Owner {
    struct VEnt *vt;            /* 0x000 */
    char pad004[0xA8 - 4];
    char pool[0x260 - 0xA8];    /* 0x0A8 */
    char **model;               /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 slot;                   /* 0x368 */
};

struct Power { char name[0x48]; u8 character; };

struct Def {
    char pad000[0x308];
    struct Power info;          /* 0x308 */
};

struct Anim {
    f32 time;
    u32 a : 5;
    u32 b : 5;
    u32 c : 1;
};

struct Fx { struct VEnt *vt; };

struct Self {
    s32 x0;
    u32 x4;
    s32 character;              /* 0x08 */
    struct Def *def;            /* 0x0C */
    struct Owner *owner;        /* 0x10 */
    f32 x14;
    s32 state;                  /* 0x18 */
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    void *vt;                   /* 0x2C */
    s32 end;                    /* 0x30 */
    s32 voice;                  /* 0x34 */
    void *anim;                 /* 0x38 */
    struct Anim anims[6];       /* 0x3C */
    s32 count;                  /* 0x6C */
    s32 cur;                    /* 0x70 */
    void *x74;                  /* 0x74 */
    void *x78;                  /* 0x78 */
};

struct PlayerSlot { s32 character; char pad[0xB4]; };
struct Clock { s32 t; };
struct Forced { s32 n; };

extern struct Db *D_003F7540;
extern struct Forced D_003F7F60;
extern struct Clock D_003F736C;
extern struct PlayerSlot D_006C2D60[];
extern char D_003B9680[];
extern char *D_003A9E20[];
extern char *D_003A9DE8[];
extern u16 D_003F8B70[];
extern char D_003F8970[];
extern char D_003DBED8[];
extern char D_003DBEE8[];
extern char D_003DBF00[];
extern char D_003DBF10[];

extern void Spell_construct(struct Self *, s32, struct Owner *, s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void *lib_memset(void *, s32, s32);
extern char *FUN_001c0498(s32);
extern char *lib_strcat(char *, char *);
extern void gads_manager_create(void);
extern void string_key_make(struct Key *, char *);
extern signed char FUN_001cdbb8(s16 *, char *);
extern s32 FUN_00108660(void *, s32, f32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void FUN_0020c790(struct Self *);
extern void FUN_0020d5f8(struct Self *);
extern void FUN_001a4640(void *, struct V3 *, f32);

static inline void anim_init(struct Anim *p)
{
    p->time = 0.0f;
    p->b = 0;
    p->a = 0;
    p->c = 0;
}

/* The character forced by D_003F7F60 (1..5) wins over the object's own. */
static inline s32 get_character(struct Self *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline char *read_string(char *name, char *field, char *table)
{
    struct Db *db = get_db();
    struct VEnt *e = &db->vt[12];
    void *obj = (char *)db + e->delta;
    struct Key k[3];

    string_key_make(&k[0], name);
    string_key_make(&k[1], field);
    string_key_make(&k[2], table);
    return ((StringFn)e->fn)(obj, &k[0], &k[1], &k[2]);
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

static inline f32 power_value(struct Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

struct Self *SpellLeapingFuryKick_construct(struct Self *self, s32 a1, s32 a2, s32 a3, struct Owner *owner, s32 a5)
{
    struct Anim *p;
    s32 n;
    s32 i;
    char buf[0x10];
    s16 times[8];
    /* the position temporary reuses the stack slot of the first lookup keys */
    union { struct Key keys[3]; struct V3 pos; } u;

    Spell_construct(self, a3, owner, a5, 1);
    self->end = 0;
    self->voice = 0;
    self->vt = D_003B9680;
    p = self->anims;
    n = 5;
    do {
        anim_init(p);
        p++;
        n--;
    } while (n != -1);
    self->count = 0;
    self->cur = 0;
    self->anim = lump_get_entry(*self->owner->model, D_003A9E20[get_character(self) - 1], 1);
    FUN_00106a88(0.01f, self->owner->pool, self->anim, 0x806);
    self->end = D_003F736C.t + FUN_001085f8(self->anim);
    {
        char *name = D_003A9E20[get_character(self) - 1];

        lib_memset(buf, 0, 0x10);
        *(u16 *)buf = D_003F8B70[0];
        buf[2] = ((u8 *)D_003F8B70)[2];
        lib_strcat(buf, FUN_001c0498(D_006C2D60[owner->slot].character));
        {
            s32 found;
            struct Db *db = get_db();
            struct VEnt *e = &db->vt[15];
            void *obj = (char *)db + e->delta;

            string_key_make(&u.keys[0], buf);
            string_key_make(&u.keys[1], name);
            string_key_make(&u.keys[2], D_003DBED8);
            found = ((FindFn)e->fn)(obj, &u.keys[0], &u.keys[1], &u.keys[2]);
            if (found) {
                self->count = FUN_001cdbb8(times, read_string(buf, name, D_003DBED8));
            }
        }
        for (i = 0; i < self->count; i++) {
            self->anims[i].time = (f32)times[i] / 60.0f;
        }
    }
    if (self->count != 0) {
        self->voice = FUN_00108660(self->anim, 3, self->anims[self->cur].time);
    }
    {
        struct VEnt *e = &self->owner->vt[42];
        struct Fx *fx = ((FxFn)e->fn)((char *)self->owner + e->delta);
        struct VEnt *se = &fx->vt[14];
        void *obj = (char *)fx + se->delta;

        ((ScaleFn)se->fn)(obj, fmin_s(2.0f, power_value(&self->def->info, D_003F8970, D_003A9DE8[(u8)get_character(self)])));
    }
    self->state = 4;
    FUN_0020c790(self);
    FUN_0020d5f8(self);
    {
        void *s = lump_get_entry(*self->owner->model, D_003DBEE8, 1);
        struct VEnt *e = &self->owner->vt[1];

        u.pos = *((PosFn)e->fn)((char *)self->owner + e->delta);
        FUN_001a4640(s, &u.pos, 1.0f);
    }
    self->x74 = lump_get_entry(*self->owner->model, D_003DBF00, 1);
    self->x78 = lump_get_entry(*self->owner->model, D_003DBF10, 1);
    return self;
}
