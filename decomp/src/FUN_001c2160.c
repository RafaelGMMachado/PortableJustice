/* FUN_001c2160: atualizacao do heroi por quadro (troca de estado, controle, aviso de vida baixa, queda para
 * fora do mapa, capa e contadores). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
struct Sub { char p0[0xC]; char *vt; };

typedef struct Obj {
    char *vt;
    s16 ang;            /* 0x004 */
    char p6[6];
    f32 height;         /* 0x00C */
    char p10[0x98];
    char pose[0x138];   /* 0x0A8 */
    f32 f1E0;           /* 0x1E0 */
    char p1E4[0x184];
    s32 f368;           /* 0x368: jogador */
    char p36C[8];
    s32 f374;           /* 0x374 */
    char p378[0x64];
    s32 f3DC;           /* 0x3DC */
    char p3E0[0x27];
    u8 f407;            /* 0x407 */
    char p408[8];
    s32 f410;           /* 0x410 */
    s32 f414;           /* 0x414 */
    char p418[0x84];
    void *cloth;        /* 0x49C */
    char p4A0[0x2C];
    f32 f4CC;           /* 0x4CC: dano pendente */
    s32 f4D0;           /* 0x4D0 */
    char p4D4[0x100];
    s32 f5D4;           /* 0x5D4 */
    char p5D8[0x154];
    struct Sub *sub[20]; /* 0x72C */
    void *model;        /* 0x77C */
    char p780[4];
    s32 f784;           /* 0x784: estado */
    s32 f788;           /* 0x788: estado anterior */
    s32 f78C;           /* 0x78C: proximo estado */
    char p790[0xC];
    char f79C[4];       /* 0x79C */
} Obj;

typedef struct Hero {
    s32 f0;
    char p4[8];
    f32 fC;             /* 0x0C: vida */
    f32 f10;            /* 0x10: vida maxima */
    char p14[0x58];
    Obj *f6C;           /* 0x6C */
    char p70[9];
    u8 f79;             /* 0x79 */
    u16 f7A;            /* 0x7A */
    char p7C[0xC];
    s8 f88;             /* 0x88 */
    char p89[0x2F];
} Hero;

typedef struct Pad {
    char p0[0xC];
    s32 held;           /* 0x0C */
    s32 pressed;        /* 0x10 */
    char p14[0x24];
} Pad;

typedef struct Query {
    Obj *o;
    f32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s16 f14;
    s32 f18;
} Query;

typedef struct Ent { s32 f0; void *f4; } Ent;

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, a) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, a); })

typedef char *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef s32 (*PFII)(void *, s32);
typedef s32 (*PFIP)(void *, void *);
typedef void (*PFV)(void *);
typedef void (*PFVP)(void *, void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 FUN_0010ec50(void *);
extern s32 FUN_0010ec68(void *);
extern Ent *lump_find_entry(void *, char *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001816a0(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00189fa8(s32, f32);
extern s32 FUN_0018a968(void);
extern s32 FUN_001a43f8(void *, void *, f32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern void FUN_001c34f0(void *, Pad *, s32);
extern void FUN_001c3b88(void *);
extern void FUN_001c4ef8(void *);
extern void FUN_001c4f68(void *);
extern s32 FUN_001c7a98(s32, s32);
extern void FUN_001c87a0(s32, s32);
extern void FUN_001c8d90(void *, void *, void *, void *, V3 *, s32, s32, f32);
extern void FUN_001c9380(void *);
extern s32 FUN_001ca4f0(void *);
extern void FUN_001ca4f8(void *);
extern s32 FUN_001ccca8(s32);
extern void FUN_001ccdc0(s32);
extern signed char player_pad_index(s32);
extern Pad *player_pad_input(s32);
extern void FUN_001cd1e0(s32);
extern void FUN_001cd440(void);
extern s32 FUN_001cd4d0(s32);
extern void FUN_001cd518(s32, s32);
extern s32 FUN_001f3c78(void *);
extern s32 FUN_00275678(void *, void *);
extern void StandardMaster_v6(void *, Query *);
extern void debug_print(s32, char *, ...);
extern void *EffectIceCube_type(void);

extern s32 D_003F6ED0;
extern void *D_003F6EFC;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern s8 D_003F758D;
extern f32 D_003F75E8;
extern struct { s32 n; } D_003F7874;
extern s32 D_003FAA60;
extern s32 D_003FABC4;
extern s32 D_003FABF0;
extern void *D_003FABF8;
extern s32 D_003FAD00[2];
extern Pad D_006C3068;
extern Hero D_006C2D60[];
extern char D_003D75B8[];
extern char D_003D75D0[];
extern char D_003D75E8[];
extern char D_003F87D8[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline s32 ne(s32 a, s32 k)
{
    return a != k;
}

static inline void query_init(Query *q, Obj *o)
{
    q->o = o;
    q->f4 = 1.0f;
    q->f8 = 0;
    q->fC = 0;
    q->f10 = 0;
    q->f14 = 0;
    q->f18 = 0;
}

static inline s32 can_enter(Obj *o, s32 n)
{
    struct Sub *t = o->sub[o->f784];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    return ((PFII)e->f)((char *)t + e->d, n);
}

static inline s32 setstate(Obj *o, s32 n)
{
    if (!can_enter(o, n))
        return 0;
    o->f78C = n;
    return 1;
}

static inline void sub_v(struct Sub *t, s32 off)
{
    struct VE *e = (struct VE *)(t->vt + off);

    ((PFV)e->f)((char *)t + e->d);
}

static inline void sub_pad(struct Sub *t, Pad *p)
{
    struct VE *e = (struct VE *)(t->vt + 0x18);

    ((PFVP)e->f)((char *)t + e->d, p);
}

void Player_v23(Obj *self)
{
    V3 unused; /* 16 bytes sem uso no começo do quadro do original */
    Query q;
    V3 v;
    V3 up;
    Pad *pad;
    s32 below;
    s32 i;

    query_init(&q, self);
    VCALL1(PFVP, VCALL(PFP, self, 0x150), 0x40, &q);
    StandardMaster_v6(self->f79C, &q);
    {
        struct VE *e = VENT(self, 0x1D8);
        char *t = (char *)self + e->d;
        V3 *p = POS(self);

        v3set(&up, 0.0f, 0.0f, self->height * 0.5f);
        v3add(&v, p, &up);
        ((PFVP)e->f)(t, &v);
    }
    if (ne(self->f78C, -1)) {
        if (can_enter(self, self->f78C)) {
            self->f788 = self->f784;
            sub_v(self->sub[self->f784], 0x10);
            if (actor_get_flags(self) & 0x800000) {
                if (ne(self->f78C, 12))
                    self->f78C = 12;
            }
            self->f784 = self->f78C;
            sub_v(self->sub[self->f784], 0x8);
        }
        self->f78C = -1;
    }
    if (!(actor_get_flags(self) & 8)) {
        D_006C2D60[self->f368].f88--;
        if (D_006C2D60[self->f368].f88 < 0)
            D_006C2D60[self->f368].f88 = 0;
    }
    FUN_001c4ef8(self);
    FUN_001c4f68(self);
    FUN_001ca4f8(self);
    FUN_00275678(self, VCALL(PFP, VCALL(PFP, self, 0x138), 0x10));
    {
        Hero *h = &D_006C2D60[self->f368];

        if (FUN_001ccca8(self->f368))
            FUN_001ccdc0(self->f368);
        self->f1E0 = h->fC;
    }
    if (D_003F7874.n || FUN_001816a0(self->f368) || D_003F6ED0
        || (D_003FABF8 && FUN_0010ec50(D_003FABF8) && !FUN_0010ec68(D_003FABF8))) {
        pad = &D_006C3068;
    } else {
        s32 other;

        pad = player_pad_input(self->f368);
        if (D_003FABF0 == 1 && !FUN_001ccca8(self->f368)) {
            s32 o = self->f368 ^ 1;
            s32 n = FUN_001cd4d0(o);
            s32 cur = n;

            if (pad->pressed & 0x8000)
                n = 2;
            else if (pad->pressed & 0x4000)
                n = 0;
            else if (pad->pressed & 0x2000)
                n = 1;
            if (cur != n) {
                FUN_001cd518(o, n);
                FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003D75B8, 1)->f4, 0, 1.0f);
            }
        }
        other = player_pad_index(self->f368);
        if (!FUN_001ccca8(other)) {
            Hero *h = &D_006C2D60[other];

            if (h->f6C && !(actor_get_flags(h->f6C) & 0x800000)) {
                f32 hp = h->fC;
                f32 r = hp / h->f10;

                if (hp > 0.0f) {
                    if (r < 0.2f) {
                        if (D_003F736C % 45 == 0)
                            FUN_00189fa8(self->f368, 0.12f);
                    } else if (r < 0.4f) {
                        if (D_003F736C % 60 == 0)
                            FUN_00189fa8(self->f368, 0.12f);
                    }
                }
            }
        }
    }
    self->f410 = 0;
    self->f414 = 0;
    self->f374 = 0;
    if ((pad->held & D_003FAD00[self->f368]) && !(D_003FAA60 & 0x10000000)
        && FUN_001c7a98(self->f368, self->f784))
        self->f374 = 1;
    if (!VCALL1(PFIP, VCALL(PFP, self, 0x150), 0x20, EffectIceCube_type()))
        sub_pad(self->sub[self->f784], pad);
    below = 0;
    if (D_006C2D60[self->f368].f0 != 2 && (self->f407 & 1) && !self->f3DC && ne(self->f784, 6) && D_003F758D) {
        v = *POS(self);
        if (FUN_001b6210(D_003F7368, &v, 8, VCALL(PFF, self, 0x28) * 0.5f) > 0.1f)
            below = 1;
    }
    if (below) {
        setstate(self, 6);
        self->f5D4 = 1;
    }
    if (!(actor_get_flags(self) & 0x800000)) {
        s32 o = self->f368 ^ 1;

        if (D_006C2D60[o].f6C && D_006C2D60[o].fC > 0.0f) {
            if (D_003FABF0 == 1) {
                if (!FUN_001ccca8(self->f368) && !FUN_0018a968()) {
                    s32 ok = 0;

                    if (ne(FUN_001ca4f0(self), 5) && ne(FUN_001ca4f0(self), 2) && ne(FUN_001ca4f0(self), 3))
                        ok = 1;
                    if (ok && (pad->pressed & 0x1000)) {
                        s32 k;

                        FUN_001cd1e0(self->f368);
                        pad = player_pad_input(self->f368);
                        k = player_pad_index(self->f368);
                        if (!FUN_001ccca8(k))
                            FUN_001c87a0(k, 0x13);
                    }
                }
            } else if ((pad->pressed & 0x1000) || (pad->held & 0x1000)) {
                if (player_pad_input(o)->pressed & 0x1000) {
                    if (D_003FABC4 != D_003F736C) {
                        FUN_001f3c78(D_006C2D60[0].f6C);
                        FUN_001f3c78(D_006C2D60[1].f6C);
                        FUN_001a43f8(lump_get_entry(D_003F87D8, D_003D75D0, 1), 0, 1.0f);
                    }
                    FUN_001cd440();
                }
            }
        }
        if (D_003F75E8 > -90000.0f && POS(self)->z < D_003F75E8) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
            self->f4CC = 1000000.0f;
            debug_print(2, D_003D75E8);
            self->f4D0 = 0;
        }
        FUN_001c3b88(self);
        FUN_001c34f0(self, pad, 0);
    }
    FUN_001c8d90(self->cloth, self->model, self->pose, self, POS(self), self->ang, 1, 1.0f);
    if (D_003F736C < 10) {
        for (i = 0; i < 3; i++)
            FUN_001c8d90(self->cloth, self->model, self->pose, self, POS(self), self->ang, 1, 1.0f);
    }
    FUN_001c9380(self);
    if (!(actor_get_flags(self) & 8)) {
        if (D_006C2D60[self->f368].f7A)
            D_006C2D60[self->f368].f7A--;
        if (D_006C2D60[self->f368].f79) {
            D_006C2D60[self->f368].f79--;
            if (!D_006C2D60[self->f368].f79)
                FUN_00188fd0(self, actor_get_flags(self) & ~0x10000000);
        }
    }
}
