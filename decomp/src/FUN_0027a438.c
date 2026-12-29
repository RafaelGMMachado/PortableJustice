/* FUN_0027a438: construtor do item coletavel; escolhe o tipo pelo nome e carrega os modelos (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct {
    void *vtbl;                 /* 0x00 */
    char pad4[0x2C - 4];
    const char *name;           /* 0x2C */
    char pad30[0xA8 - 0x30];
    s8 kind;                    /* 0xA8 */
    s32 value;                  /* 0xAC */
    void *icon;                 /* 0xB0 */
    void *model;                /* 0xB4 */
} Item;

extern struct { Obj *o; } D_003F7540;
extern char D_003BE530[];
extern char D_003F9798[];
extern char D_003F97A0[];
extern char D_003F97A8[];
extern char D_003F97B0[];
extern char D_003F97B8[];
extern char D_003F97C0[];
extern char D_003E4188[];
extern char D_003E41A8[];
extern char D_003E41E0[];
extern char D_003E41F0[];
extern char D_003E4200[];
extern char D_003E4210[];
extern s32 D_003A9EF0[];

extern void ActionProp_construct(Item *, const char *, V3 *);
extern char *lib_strstr(const char *, const char *);
extern void debug_print(s32, const char *, ...);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_sprintf(char *, const char *, ...);
extern void *lump_get_entry(void *pack, void *name, s32 n);

static inline Obj *datamgr(void)
{
    if (D_003F7540.o == 0)
        gads_manager_create();
    return D_003F7540.o;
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

Item *PowerUpProp_construct(Item *self, const char *name, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    const char *table;
    const char *text;

    ActionProp_construct(self, name, &pos);
    self->vtbl = D_003BE530;
    if (lib_strstr(name, D_003F9798)) {
        self->kind = 0;
    } else if (lib_strstr(name, D_003F97A0)) {
        self->kind = 1;
    } else if (lib_strstr(name, D_003F97A8)) {
        self->kind = 2;
    } else {
        debug_print(2, D_003E4188, name);
        debug_print(2, D_003E41A8);
    }
    self->value = D_003A9EF0[self->kind];
    table = D_003E41E0;
    text = get_text(table, self->name, D_003E41F0);
    {
        char pack[0x80];
        char file[0x80];

        lib_sprintf(pack, D_003F97B0, text);
        lib_sprintf(file, D_003E4200, get_text(table, self->name, D_003F97B8));
        self->icon = lump_get_entry(pack, file, 1);
        lib_sprintf(file, D_003E4210, get_text(table, self->name, D_003F97C0));
        self->model = lump_get_entry(pack, file, 1);
    }
    return self;
}
