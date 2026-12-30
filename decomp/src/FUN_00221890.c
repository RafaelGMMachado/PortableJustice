/* FUN_00221890 (SpellHeal): lista os aliados no raio e aplica o efeito de cura (FUN_001f0f10) em cada um; os caidos so a
 * partir do nivel 5. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Pool {
    char p00[6];
    u16 flags;              /* 0x06 */
} Pool;
typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    Pool pool;              /* 0x0A8 */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    s32 f3E0;               /* 0x3E0 */
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0x10];
    s32 f3F8;               /* 0x3F8 */
} Owner;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Node { struct Node *next; s32 f4, f8; Owner *obj; } Node;
typedef struct List { Node *head; } List;
typedef struct SpellHeal {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C: quadro inicial */
    s32 endAt;              /* 0x20: quadro final */
    char p24[8];
    VE *vt;                 /* 0x2C */
    List list;              /* 0x30 */
    s32 state;              /* 0x34 */
    s32 end;                /* 0x38 */
    s32 ev;                 /* 0x3C */
    s32 side;               /* 0x40 */
    void *anim;             /* 0x44 */
} SpellHeal;
typedef SpellHeal Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

typedef struct S64Ref { s64 v; } S64Ref;
extern S64Ref D_003F7D88;
extern char D_003F8978[], D_003F8970[], D_003DD460[];
extern s32 FUN_001f0f10(void *, f32, s32, s32, void *);

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern s64 actor_get_flags(void *);
extern f32 FUN_0019f790(Self *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_00221890(Self *);
#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
/* Valor da magia no nivel atual. */
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

void FUN_00221890(SpellHeal *self)
{
    V3 pos;
    s64 saved = D_003F7D88.v;
    Node *n;

    D_003F7D88.v = 0x40020200;
    pos = *o_pos(self->o);
#ifdef __mips__
    FUN_00322348(&pos, o_yaw(self->o), stat(self, D_003F8978) * 12.0f, -1.0f, 0.0f, (s64)0xC000 << 20, &self->list, 0, 0, 0, 1);
#else
    FUN_00322348(&pos, stat(self, D_003F8978) * 12.0f, o_yaw(self->o), -1.0f, 0.0f, (s64)0xC000 << 20, &self->list, 0, 0, 0, 1);
#endif
    D_003F7D88.v = saved;
    if (self->list.head) {
        f32 k;

        n = self->list.head;
        k = FUN_0019f790(self);

        do {
            Owner *t = n->obj;
            s64 fl = actor_get_flags(t);
            s64 down = fl & ((s64)0x8000 << 19);

            if (down && level(self) < 5)
                continue;
            if ((fl & 0x800000) && !down)
                continue;
            FUN_001f0f10(t, k, (s32)(fmax_s(0.25f, stat(self, D_003F8970)) * 60.0f), level(self), D_003DD460);
        } while ((n = n->next) != 0);
    }
}
