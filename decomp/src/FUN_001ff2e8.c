/* FUN_001ff2e8: SpellFlyingStrike, onda de choque do impacto: na primeira chamada atinge quem esta no raio,
   toca o som, treme a camera e solta o efeito; depois so aumenta o raio. Devolve 1 quando chega ao fim. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct Owner { char p0[0x260]; char **names; } Owner;
typedef struct Node { struct Node *next; s32 p4, p8; void *o; } Node;
typedef struct List { Node *head; } List;
typedef struct H { void *p; } H;
/* No original a posicao e o handle ocupam o mesmo espaco da pilha. */
typedef union Slot { V3 a; H h; } Slot;

typedef struct FlyingStrike {
    char p0[8];
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    void *o10;          /* 0x10 */
    char p14[0x30 - 0x14];
    Owner *o;           /* 0x30 */
    char p34[0x5C - 0x34];
    V3 hitPos;          /* 0x5C */
    s32 f68;            /* 0x68 */
    List list;          /* 0x6C */
    f32 radius;         /* 0x70 */
    f32 range;          /* 0x74 */
} FlyingStrike;

typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern volatile s32 D_003F736C;
extern char *D_003A9DE8[];
extern char D_003DB1D0[], D_003DB1E0[], D_003DB288[], D_003F8980[], D_006C4AC8[];

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

extern float sqrtf(float);
extern void list_free_all(void *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3, f32, s32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(BYREF(V3), f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern void handle_set(H *, void *);
extern void *handle_target(H *);
extern void FUN_001fed30(FlyingStrike *, s32, void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void debug_print(s32, char *, ...);
extern void FUN_0015ead0(s32, f32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
#ifdef __mips__
extern void FUN_001292c0(void *, V3 *, f32, f32, s32, s32, char *, s32);
#else
extern void FUN_001292c0(void *, V3 *, s32, s32, char *, s32, f32, f32);
#endif

/* o nivel forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FlyingStrike *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Info *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->kind, info->p0, stat, table);
}

#define POWER(self, stat) power_value(&(self)->sheet->info, stat, D_003A9DE8[(u8)get_level(self)])

static inline f32 v3_dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline void h_init(H *h, void *o) { h->p = 0; handle_set(h, o); }

s32 FUN_001ff2e8(FlyingStrike *self)
{
    Slot u;
    s32 unused[28];     /* espaco de temporarios que o original reserva e nao usa */
    s64 mask;
    s32 done;

    if (self->radius == 0.0f) {
        s32 count = 0;
        f32 r;
        Node *n;
        void *snd;

        self->f68 = D_003F736C;
        list_free_all(&self->list);
        r = self->range * 2.0f;
        mask = (((s64)0xB002 << 20) | 0x8080) << 2;
        FUN_00181bb8(&mask);
        u.a = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(u.a, r, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &self->list, 0, 0, 0, 0);
#else
        FUN_00322348(BYREF_ARG(u.a), r, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &self->list, 0, 0, 0, 0);
#endif
        FUN_00181bd0();
        for (n = self->list.head; n;) {
            f32 d;

            h_init(&u.h, n->o);
            d = v3_dist(&self->hitPos, o_pos(handle_target(&u.h)));
            if (d - o_rad(handle_target(&u.h)) <= self->range)
                FUN_001fed30(self, 2, handle_target(&u.h));
            n = n->next;
            count++;
            list_free_all(&u.h);
        }
        if (count > 0)
            list_free_all(&self->list);
        snd = lump_get_entry(self->o->names[0], D_003DB1D0, 1);
        if (!snd)
            debug_print(0x800, D_003DB1E0, D_003F736C);
        else
            FUN_001a43f8(snd, self->o, 1.0f);
        FUN_0015ead0(0, (f32)get_level(self) * 3.0f + 10.0f + (f32)count * 2.0f);
        debug_print(0x40, D_003DB288, D_003F736C);
        {
            void *o = self->o10;
            V3 *at = &self->hitPos;

#ifdef __mips__
            FUN_001292c0(o, at, POWER(self, D_003F8980) * 12.0f, 5.0f, 500, 0, D_006C4AC8, 0);
#else
            FUN_001292c0(o, at, 500, 0, D_006C4AC8, 0, POWER(self, D_003F8980) * 12.0f, 5.0f);
#endif
        }
    }
    done = 0;
    self->radius += 16.5f;
    if (!(self->range < self->radius))
        done = 1;
    return done;
}
