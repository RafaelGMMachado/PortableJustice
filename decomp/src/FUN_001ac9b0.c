/* Consulta um valor pelo sistema de texturas/dados com tres chaves e aplica o bonus do atributo 7.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003D51A8[][10];
extern char D_003F8240[];
extern char D_003D4BF0[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern f32 FUN_001ac7d0(s32 player, s32 slot, s32 attr, const char *name);

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

f32 FUN_001ac9b0(s32 player, s32 slot, s32 kind)
{
    const char *item = D_003D51A8[player][slot];
    const char *empty = D_003F8240;
    const char *suffix = D_003A9DE8[kind];
    Str a, b, c;
    f32 value;
    f32 bonus;

    {
        Obj *o = datamgr();
        struct VEnt *e = &o->vt[10];
        char *self = (char *)o + e->delta;

        str_init(&a, item);
        str_init(&b, empty);
        str_init(&c, suffix);
        value = ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &a, &b, &c);
    }
    bonus = FUN_001ac7d0(player, slot, 7, D_003D4BF0);
    if (bonus > 0.0f)
        value += value * bonus;
    return value;
}
