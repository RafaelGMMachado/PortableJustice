#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct Ent { s16 delta; s16 index; void *fn; } Ent;
typedef struct S9 { char s[9]; } S9;
typedef struct S10 { char s[10]; } S10;

typedef struct Base { s32 off; void *type; } Base;
typedef struct Vtab { s16 delta; s16 index; void *type; } Vtab;
typedef struct Alvo { Vtab *vt; } Alvo;

typedef struct Hero {
    u8 pad0[0x368];
    s32 slot;               /* 0x368 */
} Hero;

typedef struct Coisa {
    u8 pad0[0x64C];
    u8 *vt;                 /* 0x64C */
} Coisa;

typedef struct Self {
    u8 *vt;                 /* 0x00 */
    u8 pad4[0xA4];
    s8 tipo;                /* 0xA8 */
} Self;

typedef struct Estado {
    u8 pad0[0xC];
    f32 fC;
    f32 f10;
    u8 pad14[0x30];
    f32 f44;
    f32 f48;
    u8 pad4C[0x6C];
} Estado;

extern Estado D_006C2D60[];
extern s32 D_003F97D0;
asm(".extern D_003F97D0, 4");
extern char D_003F97D8[];
extern char D_003F97E0[];
extern S9 D_003E4220;
extern char D_003E4230[] __attribute__((aligned(8)));
extern char D_003E4240[];
extern char D_003E4250[];
extern char D_003E4268[] __attribute__((aligned(8)));
extern char D_003E4278[];
extern char D_003E4288[];
extern char D_003E42A0[] __attribute__((aligned(8)));
extern char D_003E42B0[];
extern char D_003E42C0[];
extern char D_003E42D8[];
extern char Player_type[];
extern char GameObject_type[];

extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void lib_memset(void *, s32, s32);
extern void FUN_0012d1d8(Hero *, s8);
extern void lib_strcat(char *, const char *);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_001c87a0(s32, s32);
extern void *FUN_00296300(void);
extern void message_queue_add(void *, s32, char *, char *, s32, s32);
extern Coisa *FUN_0016df08(char *, s32);
extern void FUN_0016b9f0(Coisa *, s32);
extern void FUN_0016ba78(Coisa *, f32);

static inline Hero *como_heroi(Alvo *a) {
    if (a == 0) {
        return 0;
    }
    return (Hero *)lib_dynamic_cast(a->vt->type, Player_type, 1, (char *)a + a->vt->delta, GameObject_type, a);
}

static inline void efeito(Self *self, char *banco, char *nome) {
    void *s = lump_get_entry(banco, nome, 1);
    Ent *e = (Ent *)(self->vt + 8);
    V3 v = *((V3 *(*)(void *))e->fn)((u8 *)self + e->delta);
    FUN_001a4640(s, &v, 1.0f);
}

s32 PowerUpProp_v45(Self *self, Alvo *alvo) {
    char modelo[10] __attribute__((aligned(8)));
    char texto[0x20];
    Hero *h;
    Coisa *c;

    h = como_heroi(alvo);
    if (h == 0) {
        return 0;
    }
    D_003F97D0++;
    *(S9 *)texto = D_003E4220;
    lib_memset(texto + 9, 0, 0x17);
    FUN_0012d1d8(h, self->tipo);
    switch (self->tipo) {
    case 0:
        __builtin_memcpy(modelo, D_003E4230, 10);
        lib_strcat(texto, D_003E4240);
        D_006C2D60[h->slot].fC = D_006C2D60[h->slot].f10;
        efeito(self, D_003F97D8, D_003E4250);
        break;
    case 1:
        __builtin_memcpy(modelo, D_003E4268, 10);
        lib_strcat(texto, D_003E4278);
        D_006C2D60[h->slot].f44 = D_006C2D60[h->slot].f48;
        efeito(self, D_003F97D8, D_003E4288);
        break;
    case 2:
        __builtin_memcpy(modelo, D_003E42A0, 9);
        lib_strcat(texto, D_003E42B0);
        D_006C2D60[h->slot].fC = D_006C2D60[h->slot].f10;
        D_006C2D60[h->slot].f44 = D_006C2D60[h->slot].f48;
        efeito(self, D_003F97D8, D_003E42C0);
        break;
    }
    FUN_001c87a0(h->slot, 0xE);
    if (D_003F97D0 == 1) {
        message_queue_add(FUN_00296300(), 0x1E, D_003E42D8, D_003F97E0, 0, -1);
    }
    c = FUN_0016df08(modelo, h->slot == 1 ? 2 : 1);
    FUN_0016b9f0(c, 0x32);
    FUN_0016ba78(c, 5.0f);
    {
        Ent *e = (Ent *)(c->vt + 0x98);
        ((void (*)(void *, char *))e->fn)((u8 *)c + e->delta, texto);
    }
    return 1;
}
