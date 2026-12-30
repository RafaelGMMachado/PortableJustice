/* FUN_001fc208: atualização por quadro do sopro contínuo (cone de dano): liga animação e sons, refaz o
 * cone a partir do osso, e a cada 6 quadros aplica dano em quem está dentro. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8988, 8");
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Res { char p0[0x14]; f32 f14; } Res;

/* Registro do poder na ficha do personagem. */
typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;

typedef struct Owner {
    char *vt;
    char p4[0xA4];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char pAD[0x1B3];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Target {
    char *vt;
    char p4[0x28];
    s32 id;                 /* 0x2C */
} Target;

typedef struct Cone {
    char p0[8];
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x14];
    s32 tEnd;               /* 0x28 */
    char *vt;               /* 0x2C */
    char p30[0xC];
    V3 org;                 /* 0x3C */
    V3 a;                   /* 0x48 */
    V3 b;                   /* 0x54 */
    V3 c;                   /* 0x60 */
    char p6C[0xC];
    f32 f78;                /* 0x78 */
    f32 range;              /* 0x7C */
    char p80[4];
    f32 angle;              /* 0x84 */
    s32 tHit;               /* 0x88 */
    char p8C[4];
    s32 tStart;             /* 0x90 */
    char p94[4];
    s32 snd;                /* 0x98 */
    s32 count;              /* 0x9C */
} Cone;

typedef struct Node { struct Node *next; s32 p4, p8; Target *o; } Node;
typedef struct List { Node *head; s32 p4, p8; } List;
/* No original a posição e a lista ocupam o mesmo espaço da pilha. */
typedef union Slot { V3 a; List list; } Slot;

typedef void *(*PFP)(void *);
typedef void *(*PFPP)(void *, void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFHit)(void *, s32, Target *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }
#define B36 (((s64)0x8000) << 21)

extern s32 D_003F736C;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003F8988[], D_003F89B8[], D_003D8ED0[];
extern char D_003DAE00[], D_003DAE30[], D_003DAC70[], D_003DAC88[], D_003DAE48[];
extern char D_003DACA0[], D_003DACD8[], D_003DAD00[], D_003DAD18[];

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, s32, f32);
extern Res *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, Res *, s32);
extern void FUN_00137280(void *, s32, s32, f32);
extern s32 FUN_001a43f8(Res *, void *, f32);
extern void FUN_001a36b8(s32);
#ifdef __mips__
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
#endif
extern f32 FUN_001fb8c0(Cone *, V3 *, V3 *, V3 *, V3 *);
extern void FUN_001fbc68(Cone *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, f32, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern float sqrtf(float);
extern void debug_print(s32, char *, ...);
extern s64 actor_get_flags(void *);
extern s32 FUN_0011c960(Target *, s32, s32, f32);
extern void list_free_all(List *);
extern s32 FUN_0019f710(Cone *, s32);
extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

/* Nível da arma: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline s32 level(Cone *self) { return level_of(self->level); }

/* Valor do poder no nível atual. */
static inline f32 power(Cone *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level(self)]);
}

static inline void list_free(List *l) { list_free_all(l); }
static inline s32 inside(Cone *self, Target *t, f32 d) { return d <= self->range * 1.25f + o_rad(t); }

#ifdef __mips__
void SpellColdBreath_v4(Cone *self, V3 pos)
#else
void SpellColdBreath_v4(Cone *self, BYREF_PARAM(V3, pos))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    Slot u;

    *&self->angle = power(self, D_003F8988);
    if (D_003F736C == self->tStart) {
        FUN_001f4ba0(self->o, D_003DAE00, D_003DAE30, 1, 0x803, 0, 0.1f);
        FUN_001a43f8(lump_get_entry(self->o->names[0], D_003DAC70, 1), self->o, 1.0f);
        self->snd = FUN_001a43f8(lump_get_entry(self->o->names[0], D_003DAC88, 1), self->o, 1.0f);
        FUN_001a36b8(self->snd);
        if (!self->o->f3DC) {
            Res *r = lump_get_entry(self->o->names[0], D_003DAE48, 1);

            FUN_00106a88(0.1f, self->o->pool, r, 0x3801);
            FUN_00137280(self->o, self->o->fAC - 2, 0, 0.1f);
        }
    }
    if (D_003F736C < self->tHit)
        return;
    {
        void *m = m_10(o_138(self->o));

        u.a = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e2c0(m, u.a, o_yaw(self->o), self->o->pool, 8, &self->org, 0, 1.0f);
#else
        FUN_0017e2c0(m, BYREF_ARG(u.a), o_yaw(self->o), self->o->pool, 8, &self->org, 0, 1.0f);
#endif
    }
    self->f78 = FUN_001fb8c0(self, &self->org, &self->a, &self->b, &self->c);
    FUN_001fbc68(self);
    if (D_003F736C % 6 == 0) {
        V3 v;
        V3 unused[2]; /* 32 bytes sem uso no quadro do original */
        s64 mask;
        Node *n;
        s32 cnt = 0;

        u.list.head = 0;
        mask = ((s64)0x8002 << 22) | 0x200;
        FUN_00181bb8(&mask);
        v = *o_pos(self->o);
#ifdef __mips__
        FUN_00322300(v, o_yaw(self->o), self->range * 1.25f, self->angle, ((s64)0x9000 << 21) | 0x400, &u.list, 0.0f, 0, 1);
#else
        FUN_00322300(BYREF_ARG(v), o_yaw(self->o), ((s64)0x9000 << 21) | 0x400, &u.list, 0, 1, self->range * 1.25f, self->angle, 0.0f);
#endif
        FUN_00181bd0();
        for (n = u.list.head; n; n = n->next) {
            Target *t = n->o;
            f32 d;

            cnt++;
            {
                V3 *p = o_pos(t);

                v3_sub3(&v, p, o_pos(self->o));
            }
            d = v3_len(&v);
            if (inside(self, t, d)) {
                if (D_003F736C % 20 == 0) {
                    VE *e;

                    debug_print(0x800000, D_003DACA0, t->id, t, D_003F736C);
                    e = (VE *)(self->vt + 0x38);
                    ((PFHit)e->f)((char *)self + e->d, 2, t);
                }
                if (self->tHit + 30 < D_003F736C) {
                    s32 stun = power(self, D_003F89B8) * 60.0f;
                    s32 dur = power(self, D_003D8ED0) * 60.0f;

                    if (actor_get_flags(t) & B36) {
                        s32 k = 60;

                        FUN_0011c960(t, *imax(&k, &dur), stun, 0.0f);
                    } else {
                        s32 k = 60;
                        s32 h = dur / 2;

                        FUN_0011c960(t, *imax(&k, &h), 0, 0.0f);
                    }
                }
            }
        }
        debug_print(0x40, D_003DACD8, cnt);
        list_free(&u.list);
    }
    self->count++;
    if (self->count == 60) {
        self->tEnd = D_003F736C;
    } else if (self->count >= 60 && FUN_0019f710(self, 60)) {
        char *m = o_150(self->o);
        VE *e = VENT(m, 0x20);
        void *r = ((PFPP)e->f)(m + e->d, EffectFootShuffle_type());

        if (r)
            FUN_00137490(r);
        {
            Owner *o = self->o;
            f32 k = 0.0f;

            if (o->f3DC)
                k = 0.1f;
            FUN_001f4ba0(o, D_003DAD00, D_003DAD18, 0, 0x800, 0, k);
        }
    }
}
