/* Recalcula os numeros do heroi do jogador (vida, energia, duracoes) pelo banco de dados. Nomes sao
 * hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { u8 pad[0x540]; f32 f540; } Actor;
typedef struct { s8 b0, b1, b2, kind; u8 pad[0x74]; } HeroDef;
typedef struct {
    s32 id;
    s8 b4, b5, b6, b7, b8;
    f32 maxLife, life;      /* 0x0C, 0x10 */
    s32 f14, f18;
    f32 f1C, f20, f24, f28, f2C, f30, f34;
    s32 f38, f3C;
    s16 h40, h42;
    f32 maxEnergy, energy;  /* 0x44, 0x48 */
    s32 f4C, f50, f54, f58, f5C, f60, f64, f68;
    Actor *actor;           /* 0x6C */
    s32 f70, f74, f78, f7C;
    f32 f80;
} Hero;

extern Obj *D_003F7540;
extern HeroDef D_003A5CE0[];
extern const char *D_003A6828[];
extern const char *D_003A68E8[];
extern char D_003D7698[];
extern char D_003D76B0[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_001cd0c0(Hero *);
extern u8 FUN_001aa6a8(s32, s32);
extern f32 FUN_001ac9b0(s32, s32, s32);
extern char *FUN_001bf978(char *, s32, s32, Hero *);
extern f32 FUN_001aaaa8(Hero *, f32);
extern f32 FUN_001aaec8(Hero *, f32);
extern s16 FUN_001ab2d0(Hero *, s32);
extern f32 FUN_001ab4b0(Hero *, s32);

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

void FUN_001c77d8(Hero *self)
{
    s32 slot, kind;
    HeroDef *d;

    if (self->actor == 0)
        return;
    self->f60 = 0;
    self->f20 = 1.0f;
    self->f24 = 1.0f;
    self->f1C = 1.0f;
    self->f28 = 1.0f;
    self->f38 = 0;
    self->f3C = 0;
    self->f2C = 1.0f;
    d = &D_003A5CE0[self->id];
    kind = d->kind;
    self->b4 = self->b5 = d->kind;
    self->life = query(D_003D7698, D_003A68E8[kind], D_003A6828[self->id]);
    self->life = FUN_001aaaa8(self, self->life);
    self->energy = query(D_003D76B0, D_003A68E8[self->b4], D_003A6828[self->id]);
    self->energy = FUN_001aaec8(self, self->energy);
    slot = FUN_001cd0c0(self);
    self->f80 = FUN_001ac9b0(self->id, slot, FUN_001aa6a8(self->id, slot));
    self->actor->f540 = self->f80;
    FUN_001bf978(0, self->id, 3, self);
    self->h40 = FUN_001ab2d0(self, 1);
    self->f30 = FUN_001ab4b0(self, 1);
    self->h42 = FUN_001ab2d0(self, 0);
    self->f34 = FUN_001ab4b0(self, 0);
    self->b6 = 0;
    self->b7 = 0;
    self->b8 = 0;
    self->f18 = 0;
    self->f4C = 0;
    self->life = self->life * self->f20;
    self->energy = self->energy * self->f24;
    self->maxLife = self->life;
    self->maxEnergy = self->energy;
}
