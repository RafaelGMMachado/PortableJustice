#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_001c6ea0: ator recebe um golpe: acumula dano e flags, vira para o atacante e avisa a IA. */

typedef struct VEntry { s16 d; s16 i; void *f; } VEntry;
typedef struct Obj { VEntry *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Alvo { char p0[0xC]; s32 fC; } Alvo;
typedef struct Handle { Alvo *p; } Handle;

typedef struct Golpe {
    s32 i0;
    Handle origem;      /* 0x04 */
    f32 dano;           /* 0x08 */
    s32 iC;
    s32 flags;          /* 0x10 */
} Golpe;

typedef struct Self {
    VEntry *vt;         /* 0x000 */
    char p4[0x1FE];
    s16 rumo;           /* 0x202 */
    Handle atacante;    /* 0x204 */
    char p208[0x160];
    s32 jogador;        /* 0x368 */
    char p36C[0x56];
    s16 morto;          /* 0x3C2 */
    char p3C4[0x20];
    s32 imune;          /* 0x3E4 */
    char p3E8[0xE4];
    f32 acumulado;      /* 0x4CC */
    s32 marcas;         /* 0x4D0 */
} Self;

typedef struct Jogador {
    char p0[0xC];
    f32 vida;           /* 0x0C */
    char p10[0x60];
    Obj *ia;            /* 0x70 */
    char p74[0x14];
    s8 invulneravel;    /* 0x88 */
    char p89[0x2F];
} Jogador;

typedef struct Nomeado { char p0[0x2C]; s32 nome; } Nomeado;

extern s8 D_00575A21[];
extern char D_003D76F0[];
extern char D_003D7700[];
extern s32 D_003F736C;
extern s32 D_003F7874;
extern s16 D_003FAD50;
extern s8 D_003F789E;
extern Jogador D_006C2D60[];
extern s32 D_003FACB8[2];
extern void ActorProjectile_type(void);
extern void GameObject_type(void);

extern s32 lib_strcmp(s8 *, char *);
extern double lib_fptodp(f32);
extern void *handle_target(void *);
extern void handle_set(Handle *, void *);
extern void list_free_all(Handle *);
extern void FUN_00174bc8(Handle *, void *, void *);
extern void debug_print(s32, char *, ...);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 player_is_present(s32);
extern void FUN_00145d20(s32, s32, s32, s32);
extern short FUN_00142d70(f32, f32);
extern s32 FUN_001ccca8(s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);

static inline Obj *componente(Self *o)
{
    VEntry *e = &o->vt[42];

    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void entrega(Obj *o, Golpe *g)
{
    VEntry *e = &o->vt[9];

    ((void (*)(void *, Golpe *))e->f)((char *)o + e->d, g);
}

static inline V3 *posicao(void *o)
{
    VEntry *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 ocupada(Obj *o)
{
    VEntry *e = &o->vt[8];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void reage(Obj *o, void *quem)
{
    VEntry *e = &o->vt[14];

    ((void (*)(void *, void *))e->f)((char *)o + e->d, quem);
}

static inline s32 valido(Handle *h)
{
    Alvo *p = h->p;

    return p && p->fC;
}

static inline void *converte(Obj *o)
{
    VEntry *vt;

    if (!o)
        return 0;
    vt = o->vt;
    return lib_dynamic_cast(vt[0].f, (void *)ActorProjectile_type, 1, (char *)o + vt[0].d, (void *)GameObject_type, o);
}

static inline void solta_alvo(Self *self, void *quem)
{
    list_free_all(&self->atacante);
    FUN_00174bc8(&self->atacante, (char *)quem + 0x20, quem);
}

void Player_v30(Self *self, Golpe *golpe)
{
    double n;
    Nomeado *nome;
    char *fmt;

    if (self->imune == 0 && self->morto == 0) {
        if (lib_strcmp(D_00575A21, D_003D76F0) != 0 && D_003F7874 == 0 && D_003FAD50 == 0) {
            f32 dano;
            s32 flags;
            void *src;

            entrega(componente(self), golpe);
            fmt = D_003D7700;
            n = lib_fptodp(golpe->dano);
            nome = handle_target(&golpe->origem);
            debug_print(2, fmt, n, D_003F736C, nome->nome);
            if (golpe->dano > 0.0f && D_006C2D60[self->jogador].vida > 0.0f) {
                FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
            }
            src = 0;
            dano = golpe->dano;
            flags = golpe->flags;
            if (valido(&golpe->origem)) {
                src = handle_target(&golpe->origem);
            }
            if (D_003F789E != 0 && player_is_present(self->jogador) != 0) {
                FUN_00145d20(0x40, 0, 0, 0);
            }
            if (D_006C2D60[self->jogador].invulneravel > 0) {
                D_003FACB8[self->jogador] |= 1;
            } else {
                self->acumulado += dano;
                self->marcas |= flags;
                if (src != 0) {
                    if (!(self->marcas & 0x400000)) {
                        f32 dx = posicao(self)->x - posicao(src)->x;
                        f32 dy = posicao(self)->y - posicao(src)->y;

                        self->rumo = 0x4000 - FUN_00142d70(dx, dy);
                    }
                    solta_alvo(self, src);
                }
                if (self->acumulado > 0.0f) {
                    D_003FACB8[self->jogador] |= 1;
                }
                if (FUN_001ccca8(self->jogador) != 0 && ocupada(D_006C2D60[self->jogador].ia) == 0
                    && golpe->origem.p != 0) {
                    Obj *quem = handle_target(&golpe->origem);

                    if (!(actor_get_flags(quem) & 0x40000000)) {
                        reage(D_006C2D60[self->jogador].ia, quem);
                    } else {
                        char *u = converte(quem);

                        if (u != 0) {
                            Handle h;

                            h.p = 0;
                            handle_set(&h, handle_target(u + 0x5C));
                            if (h.p != 0) {
                                Obj *ia = D_006C2D60[self->jogador].ia;
                                VEntry *e = &ia->vt[14];
                                char *o = (char *)ia + e->d;

                                ((void (*)(void *, void *))e->f)(o, handle_target(&h));
                            }
                            list_free_all(&h);
                        }
                    }
                }
            }
        }
    }
}
