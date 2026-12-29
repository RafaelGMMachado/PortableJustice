#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_0026b048: entrega o item ao ator, com nome e mensagem conforme o tipo. */

asm(".extern D_003F9638, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Ator {
    char p0[0x368];
    s32 i368;               /* 0x368 */
} Ator;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char p4[0x28];
    s32 i2C;                /* 0x02C */
    char p30[0x78];
    s32 iA8;                /* 0x0A8 */
    u32 tipo;               /* 0x0AC */
    s32 iB0;                /* 0x0B0 */
} Self;

typedef struct Fx {
    char p0[0x64C];
    VE *vt;                 /* 0x64C */
} Fx;

extern struct { s32 v; } D_003F9638;
extern Obj *D_003F81D0;
extern char D_003E3278[];
extern const char D_003E3290[];
extern const char D_003E3298[];
extern char D_003E32A0[];
extern char D_003E32B0[];
extern char D_003E32C0[];
extern char D_003E32D0[];
extern char D_003E32E0[];
extern char D_003E32F0[];
extern char D_003E3300[];
extern char D_003E3310[];
extern char D_003E3320[];
extern char D_003E3330[];
extern char D_003E3340[];
extern char D_003F9640[];
extern char D_003F9648[];
extern char D_003F9650[];
extern char D_003F9658[];
extern char D_003F9660[];
extern char D_003F9668[];
extern char D_003F9670[];
extern char D_003F9678[];

extern void Player_type(void);
extern void GameObject_type(void);
extern Ator *lib_dynamic_cast(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern s32 FUN_001719f0(void);
extern void FUN_001c87a0(s32, s32);
extern void lib_sprintf(char *, const char *, ...);
extern s32 FUN_001715b0(char *);
extern void FUN_0012d758(Obj *, Self *);
extern s32 lump_get_entry(const char *, const char *, s32);
extern void FUN_001a4640(s32, V3 *, f32);
extern u32 FUN_00188c60(Self *);
extern void *lib_memset(void *, s32, u32);
extern char *lib_strcat(char *, const char *);
extern void FUN_001488f8(V3 *, f32, f32, f32, f32, f32, f32, f32, f32, char *);
extern void string_manager_create(void);
extern s32 FUN_001aea70(char *);
extern s32 FUN_00296300(void);
extern void message_queue_add(s32, s32, char *, char *, s32, s32);
extern Fx *FUN_0016df08(char *, s32);
extern void FUN_0016b9f0(Fx *, s32);
extern void FUN_0016ba78(Fx *, f32);

static inline Ator *como_ator(Obj *o)
{
    if (o == 0)
        return 0;
    return lib_dynamic_cast(o->vt[0].f, Player_type, 1, (char *)o + o->vt[0].d, GameObject_type, o);
}

static inline V3 *posicao(Self *s)
{
    VE *e = &s->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)s + e->d);
}

static inline Obj *gerente(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

s32 BoostProp_v45(Self *self, Obj *obj)
{
    char buf[0x80];
    V3 pos;
    Ator *ator = como_ator(obj);

    if (ator == 0)
        return 0;
    if (FUN_001719f0() >= 35) {
        FUN_001c87a0(ator->i368, 12);
        return 0;
    }
    D_003F9638.v++;
    lib_sprintf(buf, D_003F9640, self->i2C, self->iA8 + 1);
    if (FUN_001715b0(buf) == 0)
        FUN_001c87a0(ator->i368, 12);
    if (self->iB0 != 0)
        self->iB0 = 0;
    FUN_0012d758(obj, self);
    {
        s32 snd = lump_get_entry(D_003F9648, D_003E3278, 1);

        pos = *posicao(self);
        FUN_001a4640(snd, &pos, 1.0f);
    }
    if (FUN_00188c60(self) % 100 < 30)
        FUN_001c87a0(ator->i368, 13);
    {
        char nome[32];
        char msg[36];

        __builtin_memcpy(nome, D_003E3290, 4);
        lib_memset(nome + 4, 0, sizeof(nome) - 4);
        __builtin_memcpy(msg, D_003E3298, 5);
        lib_memset(msg + 5, 0, sizeof(msg) - 5);
        switch (self->tipo) {
        case 0:
            lib_strcat(nome, D_003F9650);
            lib_strcat(msg, D_003E32A0);
            break;
        case 1:
            lib_strcat(nome, D_003E32B0);
            lib_strcat(msg, D_003E32C0);
            break;
        case 2:
            lib_strcat(nome, D_003E32D0);
            lib_strcat(msg, D_003E32E0);
            break;
        case 3:
            lib_strcat(nome, D_003F9658);
            lib_strcat(msg, D_003E32F0);
            break;
        case 4:
            lib_strcat(nome, D_003F9660);
            lib_strcat(msg, D_003E3300);
            break;
        case 5:
            lib_strcat(nome, D_003F9668);
            lib_strcat(msg, D_003E3310);
            break;
        default:
            lib_strcat(nome, D_003F9670);
            lib_strcat(msg, D_003E32F0);
            break;
        }
        FUN_001488f8(&pos, (f32)self->iA8 + 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9678);
        {
            Obj *g = gerente();
            VE *e = &g->vt[6];

            ((void (*)(void *, s32, V3 *))e->f)((char *)g + e->d, 0, &pos);
        }
        if (FUN_001aea70(nome) == 0)
            lib_sprintf(nome, D_003E3320);
        if (D_003F9638.v == 1)
            message_queue_add(FUN_00296300(), 30, D_003E3330, D_003E3340, 0, -1);
        {
            Fx *fx = FUN_0016df08(nome, ator->i368 != 1 ? 1 : 2);
            VE *e;

            FUN_0016b9f0(fx, 50);
            FUN_0016ba78(fx, 5.0f);
            e = &fx->vt[19];
            ((void (*)(void *, char *))e->f)((char *)fx + e->d, msg);
        }
    }
    return 1;
}
