/* FUN_00225d40: SpellProtect, junta os personagens em volta do dono e aplica o efeito em cada um que tem a flag
   0x100000. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

/* personagens achados em volta do dono */
typedef struct Node {
    struct Node *next;      /* 0x00 */
    char p04[0xC - 4];
    void *obj;              /* 0x0C */
} Node;

/* SpellProtect (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    Node *list;             /* 0x30 */
    s32 phase;              /* 0x34: 0 ativo, 1 fim */
    s32 f38;                /* 0x38 */
    s32 f3C;                /* 0x3C */
    s32 f40;                /* 0x40 */
    s32 f44;                /* 0x44 */
    s32 f48;                /* 0x48 */
    Handle h;               /* 0x4C */
    s32 f50;                /* 0x50 */
    void *res;              /* 0x54 */
} Spell;

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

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

/* mascara dos personagens procurados */
extern struct { s64 v; } D_003F7D88;
extern char D_003F8978[], D_003F89B8[], D_003D8EE0[], D_003D8ED0[];

extern f32 FUN_0019f790(Spell *);
extern f32 FUN_0019f848(Spell *);
extern u32 lib_fixunssfsi(f32);
extern s64 actor_get_flags(void *);
#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, Node **, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, Node **, s32, s32, s32, s32);
#endif
extern void FUN_001e90a8(void *, Def *, s32, s32, f32, f32, f32, s32, s32);

static inline s32 is_empty(Node **l) { return *l == 0; }

void FUN_00225d40(Spell *self)
{
    V3 pos;
    Node *n;
    s64 old = D_003F7D88.v;
    s32 yaw;

    D_003F7D88.v = 0x40820200;
    pos = *o_pos(self->obj);
    yaw = o_yaw(self->obj);
#ifdef __mips__
    FUN_00322348(&pos, yaw, VALUE(self, D_003F8978) * 12.0f, -1.0f, 0.0f, (s64)0x8000 << 20, &self->list, 0, 0, 0, 0);
#else
    FUN_00322348(&pos, VALUE(self, D_003F8978) * 12.0f, yaw, -1.0f, 0.0f, (s64)0x8000 << 20, &self->list, 0, 0, 0, 0);
#endif
    D_003F7D88.v = old;
    if (!is_empty(&self->list)) {
        f32 a, b, c;
        s32 fade, dur;

        n = self->list;
        a = FUN_0019f790(self);
        b = FUN_0019f848(self);
        c = VALUE(self, D_003F89B8);
        fade = lib_fixunssfsi(VALUE(self, D_003D8EE0) * 60.0f);
        dur = lib_fixunssfsi(VALUE(self, D_003D8ED0) * 60.0f);
        fade = dur - fade;
        do {
            void *o = n->obj;

            if (actor_get_flags(o) & 0x100000)
                FUN_001e90a8(o, self->def, get_level(self), dur, a, b, c, fade, 0);
            __asm__("" : : "r"(n)); /* nao gera instrucao: mais um uso de n desempata s3/s4 (idioma C23) */
            n = n->next;
        } while (n);
    }
}
