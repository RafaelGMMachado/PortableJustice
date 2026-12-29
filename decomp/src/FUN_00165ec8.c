#include "../include/function_names.h"
#include "../include/common.h"

/* Escolha de personagem no início da fase: lê as colunas da tabela "~~Levels" e chama a tela. */
typedef struct Str { s32 w[4]; } Str;
typedef struct VEnt { s16 delta; s16 index; void *(*fn)(void *, Str *, Str *, Str *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern s32 FUN_0019a250(void);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *, const char *);
extern s32 lib_strcmp(const char *, const char *);
extern char *lib_strcpy(char *, const char *);
extern s32 lib_sscanf(const char *, const char *, ...);
extern void FUN_00160d30(s32, s32, char *, char *, char *, char *);

asm(".extern D_003F75C8, 4");
extern Obj *D_003F7540;
extern s32 D_003F75C8;
extern char D_00575A18[];
extern char D_003CDFF8[], D_003CE790[], D_003CE7A8[];
extern char D_003F7828[], D_003F7830[], D_003F7838[], D_003F7840[];

static inline Obj *datamgr(void) {
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key) {
    string_key_make(s, key);
}

static inline void *get(Str *a, Str *b, Str *c, const char *tab, const char *row, const char *col) {
    Obj *o = datamgr();
    VEnt *e = &o->vt[12];
    char *self = (char *) o + e->delta;

    str_init(a, tab);
    str_init(b, row);
    str_init(c, col);
    return e->fn(self, a, b, c);
}

/* Consulta "existe a coluna?" escrita na própria função, com as chaves em ponteiros locais. */
#define HAS(A, B, C, COL) { \
    Obj *o = datamgr(); \
    VEnt *en = &o->vt[15]; \
    char *self = (char *) o + en->delta; \
    void *r; \
    pa = A; str_init(pa, D_003CDFF8); \
    pb = B; str_init(pb, D_00575A18); \
    pc = C; str_init(pc, COL); \
    r = en->fn(self, pa, pb, pc);
#define END_HAS }

s32 level_character_select(void) {
    Str a0, b0, c0;
    char buf[0x200];
    char name[0x200];
    Str a, b, c;
    Str d, e, f;
    s32 x, y;
    char *objective, *exclude, *cut;
    Str *pa, *pb, *pc;

    if (D_00575A18[0] != 0 && FUN_0019a250() == 0) {
        s32 ok = 0;

        HAS(&a0, &b0, &c0, D_003F7828);
        if (r != 0 && lib_strcmp(&D_00575A18[9], D_003F7830) != 0
            && (lib_strcmp(&D_00575A18[9], D_00575A18) != 0 || D_003F75C8 != 0)) {
            ok = 1;
        }
        END_HAS;
        if (ok) {
            lib_strcpy(buf, get(&a, &b, &c, D_003CDFF8, D_00575A18, D_003F7828));
            lib_sscanf(buf, D_003F7838, &x, &y);
            objective = get(&a, &b, &c, D_003CDFF8, D_00575A18, D_003CE790);
            exclude = 0;
            cut = 0;
            HAS(&a, &b, &c, D_003CE7A8);
            if (r != 0) {
                exclude = get(&d, &e, &f, D_003CDFF8, D_00575A18, D_003CE7A8);
            }
            END_HAS;
            HAS(&a, &b, &c, D_003F7840);
            if (r != 0) {
                cut = get(&d, &e, &f, D_003CDFF8, D_00575A18, D_003F7840);
            }
            END_HAS;
            lib_strcpy(name, D_00575A18);
            D_00575A18[0] = 0;
            FUN_00160d30(x, y, name, objective, exclude, cut);
            D_003F75C8 = 0;
            return 1;
        }
    }
    D_003F75C8 = 0;
    return 0;
}
