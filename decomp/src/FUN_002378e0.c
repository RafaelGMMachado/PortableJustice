/* FUN_002378e0 (SpellRainingArrows): desenha as flechas na mao e a mira no chao, girando. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 pad;                /* 0x368 */
    char p36C[0x38C];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;

/* bloco em 0x40: arcos/flechas desenhados na mao; o primeiro campo e o numero de pontos */
typedef struct Bloco {
    s32 n;
    char p04[8];
    f32 f0C;                /* 0x4C do objeto */
    char p10[0x128];
    void *model;            /* 0x178 */
    void *tex;              /* 0x17C */
} Bloco;

typedef union Flags {
    s32 w;
    u8 byte0;               /* os 6 bits usados */
    struct { u32 naMao : 1; u32 b1 : 1; u32 mira : 1; u32 rajada : 3; } b;
} Flags;

typedef struct Spell {      /* SpellRainingArrows */
    char p00[4];
    u32 seed;               /* 0x004 */
    s32 character;          /* 0x008 */
    Def *def;               /* 0x00C */
    Actor *o;               /* 0x010 */
    char p14[0x18];
    void *vt;               /* 0x02C */
    s32 state;              /* 0x030 */
    s32 tEnd;               /* 0x034 */
    s32 ev;                 /* 0x038 */
    Flags flags;            /* 0x03C */
    Bloco b;                /* 0x040 */
    V3 pos;                 /* 0x180: ponto mirado */
    s16 giro;               /* 0x18C */
    void *anim;             /* 0x190 */
    void *tex;              /* 0x194 */
    void *model;            /* 0x198 */
    s32 som;                /* 0x19C */
    s32 tStart;             /* 0x1A0 */
} Spell;

typedef struct Forced { s32 n; } Forced;

typedef struct Mtx { f32 m[9]; V3 pos; } Mtx;
typedef struct Cor { s16 r, g, b, a; } Cor;

extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003F8980[];
extern void *D_003F7368;
extern const Cor D_003F8F50[];

extern void FUN_001f7d58(Bloco *);
extern void FUN_0017ea50(void);
extern void FUN_0017ea10(void);
extern void FUN_00172898(void);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mtx *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void FUN_001430c8(Mtx *, V3 *, s16, f32);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern f32 FUN_001b5610(void *, V3 *, f32);
extern void FUN_00172608(Cor *);
extern void FUN_00172710(void);
extern void gs_send_registers(void *, void *, s32, V3 *, Mtx *, void *, s32, s32, s32);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Spell *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

static inline void mtx_zero(Mtx *m) { lib_memset(m, 0, sizeof(Mtx)); }

void SpellRainingArrows_v5(Spell *self)
{
    if (self->flags.w & 1)
        FUN_001f7d58(&self->b);
    if (self->flags.w & 4) {
        Mtx m;
        union { V3 v; Cor c; } u;
        Mtx m2;
        V3 p;

        FUN_0017ea50();
        FUN_00172898();
        mtx_zero(&m);
        FUN_00140fb0(&m);
        u.v = self->pos;
        FUN_001430c8(&m, &u.v, self->giro,
                     power_value(&self->def->info, D_003F8980, D_003A9DE8[(u8)get_character(self)]) * 12.0f * (4.0f / 30.0f));
        mtx_zero(&m2);
        FUN_00140fb0(&m2);
        FUN_00141bf0(&m2, 1, -0x8000);
        FUN_00141618(&m, &m2, &m);
        u.v = self->pos;
        self->pos.z = FUN_001b5610(D_003F7368, &u.v, 48.0f) + 12.0f;
        u.c = D_003F8F50[0];
        FUN_00172608(&u.c);
        FUN_00172710();
        FUN_0017ea10();
        p = self->pos;
        gs_send_registers(self->model, self->tex, 4, &p, &m, 0, -1, 0, 0);
        FUN_0017ea50();
        FUN_00172898();
    }
}
