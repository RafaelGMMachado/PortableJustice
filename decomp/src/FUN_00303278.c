#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
    s16 ang;        /* 0x4 */
} Obj;

typedef struct Self {
    s32 limite;     /* 0x0 */
    s32 alvo;       /* 0x4 */
    s32 h8;
    s32 voz;        /* 0xC */
    s32 fonte;      /* 0x10 */
    s32 ativo;      /* 0x14 */
    s32 h18;
    s32 som;        /* 0x1C */
} Self;

typedef struct Slot {
    char pad0[0x70];
    Obj *obj;       /* 0x70 */
    char pad74[0x44];
} Slot;

typedef struct Osso {
    char pad0[0xC];
    V3 a;           /* 0xC */
    char pad18[0xC];
    V3 b;           /* 0x24 */
} Osso;

asm(".extern D_003F9D10, 4");
asm(".extern D_003F9D1C, 4");
extern char D_003F9D08[];
extern struct { char *p; } D_003F9D10;
extern char *D_003F9D1C;
extern struct { char *p; } D_003F9D20;
extern s32 D_003F85F8;
extern s32 D_003F736C;
extern char D_003E98C8[];
extern Slot D_006C2D60[];
extern struct { u32 seed; } D_003F7278;

extern s32 FUN_00108860(s32, s32, s32, s32);
extern s32 FUN_00108660(s32, s32, f32);
extern s32 lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(s32, Obj *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern f32 FUN_00142d50(s16);
extern f32 FUN_00142c98(s16);
extern void FUN_00189318(Osso *, Obj *, s32);
extern void *FUN_0017b380(s32);
extern void *ActorProjectile_construct_0027bd50(void *, Obj *, V3 *, V3 *, s32, char *);
extern void FUN_0027d468(void *, f32);
extern void FUN_00303670(Self *, Obj *);
extern Obj *handle_target(s32 *);
extern void FUN_002fabc8(Obj *, V3 *, f32);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline f32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536);
}

static inline s32 resto(s32 a, s32 b) {
    return a % b;
}

static inline void direcao(V3 *r, Obj *o) {
    f32 s = FUN_00142d50(o->ang);
    f32 c = FUN_00142c98(o->ang);

    r->x = s;
    r->y = -c;
    r->z = 0.0f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 vale(s32 *h) {
    return *h != 0;
}

typedef union {
    struct {
        V3 a __attribute__((aligned(16)));
        Osso m __attribute__((aligned(16)));
        V3 b __attribute__((aligned(16)));
    } x;
    struct {
        V3 d __attribute__((aligned(16)));
        V3 r __attribute__((aligned(16)));
    } y;
} Quadro;

s32 TheKeyStateAttack_RapidFireAttack_v5(Self *self, Obj *o) {
    Quadro u;
    if (self->voz != 0 &&
        !FUN_00108860(CALL0(s32, CALL0(Obj *, CALL0(Obj *, o, 0x120), 0x40), 0x58), self->fonte, self->voz, 1)) {
        if (self->ativo == 0) {
            s32 i;
            f32 vol;

            self->ativo = 1;
            self->voz = FUN_00108660(self->fonte, 3, 4.2833333f);
            vol = 1.0f;
            FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D10.p, 1), o, vol);
            self->som = FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D1C, 1), o, vol);
            FUN_001a36b8(self->som);
            for (i = 0; i < D_003F85F8; i++) {
                Obj *h = D_006C2D60[i].obj;

                if (h != 0) {
                    if (rnd() < 0.5f) {
                        ((void (*)(void *, s32))VT(h, 0x48)->fn)((char *)h + VT(h, 0x48)->d, 1);
                    } else {
                        VE *e = VT(h, 0x68);
                        char *th = (char *)h + e->d;

                        direcao(&u.y.d, o);
                        ((void (*)(void *, V3 *, f32))e->fn)(th, &u.y.d, 0.4f);
                    }
                }
            }
        } else {
            self->voz = 0;
            self->ativo = 0;
            FUN_001a4038(self->som);
            self->som = -1;
            FUN_001a43f8(lump_get_entry(D_003F9D08, D_003F9D20.p, 1), o, 1.0f);
        }
    }
    if (self->ativo != 0) {
        FUN_00189318(&u.x.m, o, 0x10);
        v3set(&u.x.a, u.x.m.a.x, u.x.m.a.y, u.x.m.a.z);
        v3set(&u.x.b, u.x.m.b.x, u.x.m.b.y, u.x.m.b.z);
        if (resto(D_003F736C, 6) == 0) {
            FUN_0027d468(ActorProjectile_construct_0027bd50(FUN_0017b380(0xD0), o, &u.x.b, &u.x.a, 0x3A, D_003E98C8), 20.0f);
        }
    } else {
        FUN_00303670(self, o);
        u.y.d.x = 0.0f;
        u.y.d.y = 0.0f;
        u.y.d.z = 0.0f;
        if (vale(&self->alvo)) {
            Obj *t = handle_target(&self->alvo);
            V3 *p = CALL0(V3 *, t, 0x8);
            V3 *q = CALL0(V3 *, o, 0x8);
            v3set(&u.y.r, p->x - q->x, p->y - q->y, p->z - q->z);
            u.y.d = u.y.r;
            FUN_002fabc8(o, &u.y.d, 0.5f);
        }
    }
    return D_003F736C < self->limite;
}
