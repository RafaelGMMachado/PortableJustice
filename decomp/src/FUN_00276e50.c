/* Consulta um valor inteiro do banco de dados para o objeto, pelo indice do campo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { char s[0x40]; } Buf;
typedef struct { s32 type; f32 value; } Result;
typedef struct { u8 pad0[0x260]; const char **name; } Self;

extern Obj *D_003F7540;
extern Buf D_003E3AD0;
extern const char *D_003A9EC8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern char *lib_strncat(char *, const char *, s32);

typedef Result *(*GetFn)(void *, Str *, Str *, Str *, s32);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

s32 FUN_00276e50(Self *self, s32 field, const char *row)
{
    Buf buf = D_003E3AD0;
    Result *res;

    lib_strncat(buf.s, *self->name, 0x3F);
    {
        Obj *o = datamgr();
        VEnt *e = &o->vt[5];
        char *p = (char *)o + e->delta;
        Str a, b, c;

        string_key_make(&a, buf.s);
        string_key_make(&b, row);
        string_key_make(&c, D_003A9EC8[field]);
        res = ((GetFn)e->fn)(p, &a, &b, &c, 1);
    }
    if (res && res->type == 1)
        return (s32)res->value;
    return -1;
}
