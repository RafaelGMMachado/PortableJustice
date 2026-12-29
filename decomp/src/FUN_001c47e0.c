/* FUN_001c47e0: soma experiencia ao heroi do jogador e, ao subir de nivel, atualiza os atributos pelo
 * banco de dados, liga o efeito e mostra o aviso (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8608, 4");

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct {
    s8 b0, b1, b2, kind;
    s32 points;                 /* 0x04 */
    f32 xp;                     /* 0x08 */
    f32 need;                   /* 0x0C */
    f32 total;                  /* 0x10 */
    u8 pad[0x78 - 0x14];
} HeroDef;

typedef struct {
    s32 id;                     /* 0x00 */
    s8 level;                   /* 0x04 */
    u8 rank;                    /* 0x05 */
    char p06[0x10 - 6];
    f32 life;                   /* 0x10 */
    char p14[0x48 - 0x14];
    f32 energy;                 /* 0x48 */
    char p4C[0x68 - 0x4C];
    s8 leveled;                 /* 0x68 */
    char p69[0x6C - 0x69];
    void *actor;                /* 0x6C */
    char p70[0xB8 - 0x70];
} Hero;

typedef struct {
    char p0[0x368];
    s32 player;                 /* 0x368 */
} Self;

extern Hero D_006C2D60[];
extern HeroDef D_003A5CE0[];
extern const char *D_003A6828[];
extern const char *D_003A68E8[];
extern Obj *D_003F7540;
extern s32 D_003F8608;
extern char D_003D7670[];
extern char D_003D7688[];
extern char D_003D7698[];
extern char D_003D76B0[];
extern char D_003D76C0[];
extern char D_003F8828[];
extern char D_003F8830[];

extern void FUN_001a5e98(void);
extern f32 FUN_001abd20(s32 level);
extern void FUN_001bf708(s32 player);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern f32 FUN_001aaaa8(Hero *, f32);
extern f32 FUN_001aaec8(Hero *, f32);
extern void FUN_001abb80(Hero *);
extern void *FUN_00296300(void);
extern void message_queue_add(void *, s32, char *, char *, s32, s32);
extern s64 actor_get_flags(void *);
extern void FUN_0012bd30(void *, s32);
extern void *FUN_0016df08(char *, s32);
extern void FUN_0016b9f0(void *, s32);
extern void FUN_0016ba78(void *, f32);

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 query_int(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline f32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

void hero_add_experience(Self *self, f32 amount)
{
    Hero *h = &D_006C2D60[self->player];
    HeroDef *d;
    void *msg;

    if (h->level >= 20)
        return;
    d = &D_003A5CE0[h->id];
    d->xp += amount;
    d->total += amount;
    FUN_001a5e98();
    if (d->xp >= d->need) {
        h->leveled = 1;
        h->rank++;
        d->xp = 0.0f;
        h->level = h->rank;
        d->kind = h->rank;
        d->need = FUN_001abd20((s8)h->rank) - d->total;
        if (d->need < 0.0f)
            d->need = 0.0f;
        FUN_001bf708(self->player);
        d->points += query_int(D_003D7670, D_003A68E8[h->level], D_003D7688);
        h->life = query(D_003D7698, D_003A68E8[h->level], D_003A6828[h->id]);
        h->life = FUN_001aaaa8(h, h->life);
        h->energy = query(D_003D76B0, D_003A68E8[h->level], D_003A6828[h->id]);
        h->energy = FUN_001aaec8(h, h->energy);
        FUN_001abb80(h);
        if (!(D_003F8608 & 4)) {
            message_queue_add(FUN_00296300(), 0x78, D_003D76C0, D_003F8828, 0, -1);
            D_003F8608 |= 4;
            if (h->actor && !(actor_get_flags(h->actor) & 0x800000))
                FUN_0012bd30(h->actor, 1);
        } else {
            if (h->actor && !(actor_get_flags(h->actor) & 0x800000))
                FUN_0012bd30(h->actor, 0);
        }
        {
            s32 k = self->player == 1 ? 2 : 1;

            msg = FUN_0016df08(D_003F8830, k);
        }
        FUN_0016b9f0(msg, 0x32);
        FUN_0016ba78(msg, 5.0f);
    }
}
