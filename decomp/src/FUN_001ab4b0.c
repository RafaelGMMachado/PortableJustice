/* Valor de um poder do heroi (posicao +3) somado a um campo do heroi, maximo 3. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; u8 pad[0x34]; f32 f38; f32 f3c; } Hero;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003A6400[];
extern char D_003D4B30[];
extern char D_003D4B50[];
extern char D_003D4B68[];
extern char D_003D4B78[];
extern char D_003D4B88[];
extern u64 D_003F8260[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_001cd0c0(Hero *hero);
extern unsigned char FUN_001aa720(Hero *hero, s32 slot);
extern void *lib_memset(void *dst, s32 v, s32 n);
extern char *lib_strcat(char *dst, const char *src);
extern f32 FUN_001ac7d0(s32 player, s32 slot, u8 attr, const char *name);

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

static inline f32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

f32 FUN_001ab4b0(Hero *hero, s32 flag)
{
    s32 slot = FUN_001cd0c0(hero) + 3;
    s32 level = FUN_001aa720(hero, slot);
    const char *dmg = flag ? D_003D4B78 : D_003D4B88;
    f32 value = query(D_003D4B30, dmg, D_003A9DE8[level]);
    value += flag ? hero->f38 : hero->f3c;

    if (level > 0) {
        f32 bonus = 0.0f;
        s32 i;

        for (i = 2; i < 8; i++) {
            u64 buf[4];

            lib_memset(buf, 0, 0x20);
            buf[0] = D_003F8260[0];
            lib_strcat((char *)buf, D_003A6400[i]);
            lib_strcat((char *)buf, dmg);
            bonus += FUN_001ac7d0(hero->id, slot, i, (char *)buf);
        }
        if (bonus > 0.0f)
            value += bonus;
    }
    if (3.0f < value)
        value = 3.0f;
    return value;
}
