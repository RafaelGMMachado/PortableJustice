/* Define o indice do nome do jogador na lista D_003A5550; sem nome, busca-o nos dados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern char D_003CDFF8[];
extern char D_00575A21[];
extern char D_003CE3E8[];
extern const char *D_003A5550[];
extern s8 D_003FAC70[2];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_strlen(const char *s);
extern s32 lib_strncmp(const char *a, const char *b, s32 n);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 has(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[15];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline const char *get_text(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[12];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((const char *(*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

void FUN_00162fe8(s32 player, const char *name)
{
    s32 i;

    D_003FAC70[player] = 8;
    if (name == 0) {
        const char *table = D_003CDFF8;
        const char *row = D_00575A21;
        const char *col = D_003CE3E8;

        if (has(table, row, col))
            name = get_text(table, row, col);
    }
    if (name != 0) {
        for (i = 0; D_003A5550[i] != 0; i++) {
            if (lib_strncmp(name, D_003A5550[i], lib_strlen(D_003A5550[i])) == 0) {
                D_003FAC70[player] = i;
                break;
            }
        }
    }
}
