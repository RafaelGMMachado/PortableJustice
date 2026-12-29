/* FUN_00112788: consulta um texto na tabela de dados (chave do objeto), monta o nome do
 * recurso e inicia o efeito no sub-objeto +0xDC. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct Self {
    char pad0[0x2C];
    char *name;
    char pad30[0xAC];
    char slot[4];
} Self;

extern Obj *D_003F7540;
extern char D_003F6E68[];
extern char D_003C9D90[];
extern char D_003C9DA0[];
extern char D_003C9DF8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_sprintf(char *, const char *, ...);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001068b8(void *, void *, s32, f32, f32, f32, f32, f32);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

/* slot/s: forma artificial (a original em C++ e desconhecida); o jogo calcula o endereco do
 * sub-objeto junto da consulta, no mesmo registrador do self. */
static inline const char *get_text(const char *table, const char *row, const char *col, void **slot, Self *s)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[12];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    *slot = s->slot;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((const char *(*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

void FUN_00112788(Self *self)
{
    char buf[0x100];
    void *res;
    void *slot;

    lib_sprintf(buf, D_003F6E68, get_text(D_003C9D90, self->name, D_003C9DA0, &slot, self));
    res = lump_get_entry(buf, D_003C9DF8, 1);
    FUN_001068b8(slot, res, 4, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
}
