/* FUN_0024c1f0: construtor de SpellFlyingStrike, derivado de FUN_0019f2c8 (vtable D_003BBAF8). Guarda o dono e o
   angulo, le o alcance, procura um alvo a frente e toca a animacao de subida; devolve self. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct H { void *p; } H;

typedef struct Owner {
    char p0[0xA8];
    char pool[4];       /* 0x0A8 */
    char pAC[0x260 - 0xAC];
    char **names;       /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;           /* 0x3DC */
} Owner;

typedef struct FlyingStrike {
    char p0[8];
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    Owner *o10;         /* 0x10 */
    char p14[0x18 - 0x14];
    s32 f18;            /* 0x18 */
    char p1C[0x2C - 0x1C];
    char *vt;           /* 0x2C */
    Owner *o;           /* 0x30 */
    H target;           /* 0x34 */
    s16 yaw;            /* 0x38 */
    s16 yaw0;           /* 0x3A */
    V3 vel;             /* 0x3C */
    f32 f48;            /* 0x48 */
    s32 t4C;            /* 0x4C */
    s32 t50;            /* 0x50 */
    s32 t54;            /* 0x54 */
    f32 f58;            /* 0x58 */
    V3 v5C;             /* 0x5C */
    s32 f68;            /* 0x68 */
    H h6C;              /* 0x6C */
    f32 f70;            /* 0x70 */
    f32 f74;            /* 0x74 */
    f32 f78;            /* 0x78 */
    V3 v7C;             /* 0x7C */
    f32 f88;            /* 0x88 */
    s32 f8C;            /* 0x8C */
} FlyingStrike;

asm(".extern D_003F90F0, 4");

typedef struct Counter { s32 n; } Counter;
extern Counter D_003F736C;
extern char *D_003A9DE8[];
extern char D_003BBAF8[], D_003F8980[], D_003E0AD8[], D_003E0F70[], D_003E0F90[], D_003E0B08[];
extern V3 D_004D5838;
typedef struct StrRef { char *p; } StrRef;
extern StrRef D_003F90F0;

extern void Spell_construct(FlyingStrike *, s32, Owner *, s32, s32);
extern void handle_set(H *, void *);
extern void *handle_target(H *);
extern void list_free_all(H *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void *FUN_001f4d80(Owner *, s32, s32, TargetMask, s32, f32, f32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void debug_print(s32, char *, ...);

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void h_init(H *h, void *o) { h->p = 0; handle_set(h, o); }

static inline f32 power(Info *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->kind, info->p0, stat, table);
}

FlyingStrike *SpellSGFlyingStrike_construct(FlyingStrike *self, s16 yaw, s32 a2, s32 level, Owner *o, s32 a5)
{
    char *name;
    void *res;
    void *t;
    struct { H h; s32 pad[3]; } tmp;

    Spell_construct(self, level, o, a5, 1);
    self->vt = D_003BBAF8;
    h_init(&self->target, 0);
    v3_zero(&self->vel);
    v3_zero(&self->v5C);
    self->h6C.p = 0;
    v3_zero(&self->v7C);
    self->o = o;
    self->yaw = yaw;
    self->yaw0 = yaw;
    self->f48 = 15.0f;
    self->f58 = 0.0f;
    self->f8C = 0;
    self->f70 = 0.0f;
    self->t4C = D_003F736C.n;
    self->f68 = 0;
    self->t54 = 0;
    self->f74 = power(&self->sheet->info, D_003F8980, D_003A9DE8[(u8)level]) * 12.0f;
    self->v7C = D_004D5838;
    self->f88 = 0.0f;
    debug_print(0x40, D_003E0AD8, D_003F736C.n);
    {
        s64 mask = (((s64)0x8002 << 20) | 0x8080) << 2;

        FUN_00181bb8(&mask);
        t = FUN_001f4d80(self->o, self->o10->f3DC, 1, -1, 0, 120.0f, 720.0f, 70.0f);
        FUN_00181bd0();
    }
    if (t) {
        h_init(&tmp.h, t);
        handle_set(&self->target, handle_target(&tmp.h));
        list_free_all(&tmp.h);
    }
    if (self->o->f3DC) {
        name = D_003E0F70;
        res = lump_get_entry(self->o->names[0], name, 1);
    } else {
        name = D_003E0F90;
        res = lump_get_entry(self->o->names[0], name, 1);
    }
    if (!res) {
        debug_print(0x800, D_003E0B08, name);
    } else {
        FUN_00106a88(0.1f, self->o->pool, res, 0x806);
        self->t50 = FUN_001085f8(res) + D_003F736C.n;
        FUN_001a43f8(lump_get_entry(self->o10->names[0], D_003F90F0.p, 1), self->o10, 1.0f);
        self->f18 = 7;
    }
    return self;
}
