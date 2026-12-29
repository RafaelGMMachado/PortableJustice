#include "../include/function_names.h"
#include "../include/common.h"

/* Pre-carrega o pacote do jogador: o padrao, ou o de cada nome da lista contido no texto lido. Nomes sao hipoteses. */
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern char D_003CDFF8[];
extern char D_00575A21[];
extern char D_003CE3E8[];
extern char D_003CE3F8[];
extern char D_003CE408[];
extern const char *D_003A5550[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern char *lump_get(const char *);
extern char *lib_strstr(const char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);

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

void FUN_00162e38(void)
{
    const char *table = D_003CDFF8;
    const char *row = D_00575A21;
    const char *col = D_003CE3E8;

    if (!has(table, row, col)) {
        lump_get(D_003CE3F8);
    } else {
        const char *text = get_text(table, row, col);
        s32 i;

        for (i = 0; D_003A5550[i] != 0; i++) {
            if (lib_strstr(text, D_003A5550[i])) {
                char buf[0x20];

                lib_sprintf(buf, D_003CE408, D_003A5550[i]);
                lump_get(buf);
            }
        }
    }
}
