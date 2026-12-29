/* FUN_001be480: devolve a lista de itens da categoria pedida; na primeira vez monta o nome da linha
 * ("prefixo" + personagem), busca o texto no banco de dados e o converte em ids. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct {
    s32 type;               /* 0x00 */
    u8 pad4[0x68];
    Obj *actor;             /* 0x6C */
} Info;

typedef struct {
    s16 ids[82][8];         /* 0x000 */
    s8 count[0x88];         /* 0x520 */
    Info *info;             /* 0x5A8 */
} Self;

extern Obj *D_003F7540;
extern const char *D_003A6638[];
extern char D_003D5DA0[];
extern char D_003D5DB0[];
extern u8 D_003F85B8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void *lib_memset(void *dst, s32 v, s32 n);
extern char *lib_strcat(char *dst, const char *src);
extern const char *FUN_001c0498(s32);
extern s32 Power_EffectShapeShift_type(void);
extern signed char FUN_001cdbb8(s16 *, const char *);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline s32 has(Str *pa, Str *pb, Str *pc, const char *table, const char *row)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[15];
    char *p = (char *)o + e->delta;
    Str *a, *b, *c;

    a = pa;
    str_init(a, table);
    b = pb;
    str_init(b, row);
    c = pc;
    str_init(c, D_003D5DB0);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c);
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

static inline s32 carrying(Obj *actor)
{
    struct VEnt *e = &actor->vt[42];
    Obj *o = ((Obj *(*)(void *))e->fn)((char *)actor + e->delta);
    struct VEnt *f = &o->vt[4];
    char *p = (char *)o + f->delta;

    return ((s32 (*)(void *, s32))f->fn)(p, Power_EffectShapeShift_type());
}

s32 FUN_001be480(Self *self, s16 *out, s32 kind)
{
    s32 idx = kind - 0x19;
    s32 n = self->count[idx];
    s32 i;

    if (n == 0) {
        const char *key = D_003A6638[kind];
        char name[0x20];
        Str a, b, c;

        lib_memset(name, 0, 0x20);
        *(u16 *)name = *(u16 *)D_003F85B8;
        name[2] = D_003F85B8[2];
        if (self->info->type != 1) {
            lib_strcat(name, FUN_001c0498(self->info->type));
        } else if (!carrying(self->info->actor)) {
            lib_strcat(name, FUN_001c0498(self->info->type));
        } else {
            lib_strcat(name, D_003D5DA0);
        }
        if (has(&a, &b, &c, name, key)) {
            n = FUN_001cdbb8(self->ids[idx], get_text(name, key, D_003D5DB0));
            self->count[idx] = n;
        } else {
            self->ids[idx][0] = -1;
            self->count[idx] = 0;
        }
    }
    for (i = 0; i < n; i++) {
        out[i] = self->ids[idx][i];
    }
    return n;
}
