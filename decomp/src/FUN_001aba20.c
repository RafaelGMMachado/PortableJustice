/* Irma da FUN_001ac9b0: consulta o valor do item e soma o bonus do atributo 3 ou 5. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003A9DA8[];
extern char D_003D4B98[];
extern char D_003D4BA8[];
extern char D_003D4BC0[];
extern s32 lib_strcasecmp(const char *a, const char *b);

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

f32 FUN_001aba20(s32 player, const char *name, s32 slot, s32 kind)
{
    const char *item = D_003A9DA8[player];
    const char *suffix = D_003A9DE8[kind];
    Str a, b, c;
    f32 value;
    f32 bonus;
    s32 attr;

    {
        Obj *o = datamgr();
        struct VEnt *e = &o->vt[10];
        char *self = (char *)o + e->delta;

        str_init(&a, item);
        str_init(&b, name);
        str_init(&c, suffix);
        value = ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &a, &b, &c);
    }
    attr = lib_strcasecmp(name, D_003D4B98) == 0 ? 5 : 3;
    if (attr == 5)
        bonus = FUN_001ac7d0(player, slot, 5, D_003D4BA8);
    else
        bonus = FUN_001ac7d0(player, slot, attr, D_003D4BC0);
    if (bonus > 0.0f)
        value += bonus;
    return value;
}
