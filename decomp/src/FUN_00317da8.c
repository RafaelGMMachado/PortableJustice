#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
    char pad4[0x3C];
    u64 bits;       /* 0x40 */
} Obj;

typedef struct No {
    struct No *prox;
    s32 h4;
    s32 h8;
    Obj *obj;       /* 0xC */
} No;

typedef struct Self {
    char *vt;
    char pad4[0x1C];
    char h20[0xF8];
    s32 h118;       /* 0x118 */
    s32 h11C;       /* 0x11C */
    s32 h120;       /* 0x120 */
    s32 h124;
    s32 h128;       /* 0x128 */
    s32 h12C;
    s32 tempo;      /* 0x130 */
    s32 h134;       /* 0x134 */
    s32 limite;     /* 0x138 */
    s32 vivos;      /* 0x13C */
    s32 total;      /* 0x140 */
    s32 h144;       /* 0x144 */
    f32 h148;       /* 0x148 */
    char pad14C[0x10];
    No *lista;      /* 0x15C */
} Self;

asm(".extern D_003F9E5C, 4");
asm(".extern D_003F9E60, 4");
asm(".extern D_003F9E68, 4");
extern struct { f32 v; } D_003F9E5C;
extern struct { f32 v; } D_003F9E60;
extern s32 D_003F9E68;
extern char D_003EB750[];
extern char D_003EB7C0[];
extern char D_003EB7D0[];
extern char D_003EB7E0[];
extern char D_003EB7F8[];
extern char D_003EB810[];
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void FUN_00174ae0(No *);
extern void FUN_00135ee8(Obj *, s32);
extern s32 lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, s32, s32);
extern Obj *FUN_001846f0(char *, V3 *, s32, s32);
extern void FUN_001a4640(s32, V3 *, f32);
extern void FUN_00139e98(f32, Obj *);
extern void FUN_00174bc8(No **, void *, Obj *);
extern void FUN_002cae10(Obj *, char *);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline s32 igual(s32 v, s32 lim) {
    return v == lim;
}

#define ALVO() CALL0(void *, CALL0(Obj *, CALL0(Obj *, self, 0x120), 0x40), 0x58)

static inline Obj *cria(char *nome, Self *self, V3 *pos) {
    *pos = *CALL0(V3 *, self, 0x8);
    return FUN_001846f0(nome, pos, (s16)(CALL0(s32, self, 0x18) + 0x3FFF), 0);
}

void FUN_00317da8(Self *self) {
    if (self->h118 != 0) {
        No *n = self->lista;

        if (n != 0) {
            do {
                Obj *o = n->obj;

                if (actor_get_flags(o) & 0x800000) {
                    No *x = n;

                    n = n->prox;
                    FUN_00174ae0(x);
                    FUN_00135ee8(o, 0);
                    self->vivos--;
                } else {
                    n = n->prox;
                }
            } while (n != 0);
        }
        if (self->vivos < self->limite) {
            self->h118 = 0;
            self->h11C = 1;
            self->tempo = 0;
            self->h148 = D_003F9E60.v;
        }
    } else if (self->h11C != 0) {
        s32 fim;

        if (D_003F9E68 != 0) {
            self->h144++;
        }
        fim = 0x78;
        if (self->tempo == 0x32) {
            s32 h = lump_get_entry(D_003EB750, D_003EB7C0, 1);

            FUN_00106a88(0.1f, ALVO(), h, 4);
            D_003F9E68 = 1;
            self->h128 = 1;
        }
        if (self->tempo == fim) {
            s32 h = lump_get_entry(D_003EB750, D_003EB7D0, 1);

            FUN_00106a88(0.0f, ALVO(), h, 3);
            self->h120 = 1;
            self->h11C = 0;
            self->h128 = 0;
            D_003F9E68 = 0;
        }
    } else if (self->h120 != 0) {
        V3 pos;
        Obj *o;

        o = cria(D_003EB7E0, self, &pos);
        if (o != 0) {
            s32 h;
            Obj *p;

            FUN_00188fd0(o, actor_get_flags(o) | ((u64)0x8100 << 28));
            h = lump_get_entry(D_003EB750, D_003EB7F8, 1);
            pos = *CALL0(V3 *, self, 0x8);
            FUN_001a4640(h, &pos, 1.0f);
            FUN_00139e98(0.08f, o);
            FUN_00174bc8(&self->lista, self->h20, o);
            FUN_002cae10(o, D_003EB810);
            FUN_00188fd0(o, actor_get_flags(o) | 0x200000);
            p = CALL0(Obj *, CALL0(Obj *, o, 0x120), 0x68);
            ((void (*)(void *, f32))VT(p, 0x50)->fn)((char *)p + VT(p, 0x50)->d, 10000.0f);
            o->bits = (o->bits & (((u64)0xFF03FFFF << 32) | 0xFFFFFFFF)) | ((u64)0x8000 << 39);
            self->vivos++;
            self->total++;
        }
        self->h118 = 1;
        self->h120 = 0;
        self->h148 = D_003F9E5C.v;
        self->h134 = 1;
        self->tempo = 0;
    }
}
