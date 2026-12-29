/* Toca o som de um objeto, com o nome montado a partir do banco de dados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct Snd Snd;
typedef struct Self {
    VEnt *vt;
    char pad4[0x28];
    const char *name;   /* 0x2C */
    char pad30[0xB8];
    s8 muted;           /* 0xE8 */
} Self;

extern Obj *D_003F7540;
extern char D_003E3528[];
extern char D_003E3648[];
extern char D_003F96A0[];
extern char D_003F96A8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_sprintf(char *buf, const char *fmt, ...);
extern Snd *lump_get_entry(char *a, char *b, s32 c);
extern void *FUN_001a4640(Snd *s, V3 *pos, f32 vol);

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

static inline s32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[12];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline const char *get_kind(Self *o) {
    VEnt *e = &o->vt[13];
    return ((const char *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *get_pos(Self *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_0026f730(Self *self)
{
    if (self->muted == 0) {
        char buf[0x80];
        s32 n = query(D_003E3528, self->name, D_003F96A0);
        Snd *snd;

        lib_sprintf(buf, D_003E3648, n, get_kind(self));
        snd = lump_get_entry(D_003F96A8, buf, 1);
        {
            V3 tmp = *get_pos(self);

            FUN_001a4640(snd, &tmp, 1.0f);
        }
    }
}
