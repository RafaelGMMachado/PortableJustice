/* Monta a lista de linhas de um texto rolante a partir da tabela D_003CA530 (titulo + linhas). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 a, b, c, d; } Key;
typedef struct Line {
    u16 *title;             /* 0x0 */
    u16 *text;              /* 0x4 */
    f32 y;                  /* 0x8 */
    struct Line *next;      /* 0xC */
} Line;
typedef struct Roll {
    Line *head;             /* 0x00 */
    u8 p4[8];
    f32 fC, f10, f14, f18;  /* 0x0C */
    u8 p1C[8];
    s32 f24;                /* 0x24 */
} Roll;

extern Any *D_003F7540;
extern Any *D_003F81D0;
extern s32 D_003FA1A8;
extern char D_003CA530[];

extern void FUN_00119140(Roll *);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern void string_manager_create(void);
extern f32 FUN_0019c268(f32);
extern void *FUN_0017c778(s32);
extern void *FUN_0017c7a0(s32);
extern s32 FUN_00148758(u16 *);
extern void FUN_001485d0(u16 *, u16 *);
extern s32 FUN_0019c1c8(s32);
extern void FUN_00118780(Roll *, s32);

static inline Any *get_db(void) {
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

static inline Any *get_strings(void) {
    if (D_003F81D0 == 0) string_manager_create();
    return D_003F81D0;
}

static inline u16 *text(Any *o, char *name, char *table) {
    VEnt *e = &o->vt[3];

    return e->fn((char *)o + e->delta, name, table);
}

static inline u16 *text_fmt(Any *o, char *name, u16 *out, s32 size, char *table) {
    VEnt *e = &o->vt[4];

    return e->fn((char *)o + e->delta, name, out, size, table);
}

void credits_build_lines(Roll *self, s32 big)
{
    u16 buf[0x400];
    Key key;
    char *table;
    s32 count, i;
    char *name;
    u16 *s;
    Line *line, *prev;

    if (self->head)
        FUN_00119140(self);
    table = D_003CA530;
    {
        Any *db = get_db();
        VEnt *e = &db->vt[20];
        char *o = (char *)db + e->delta;

        string_key_make(&key, table);
        count = ((s32 (*)())e->fn)(o, &key);
    }
    {
        Any *db = get_db();
        VEnt *e = &db->vt[24];
        char *o = (char *)db + e->delta;

        string_key_make(&key, table);
        name = e->fn(o, &key, 0);
    }
    s = text(get_strings(), name, table);
    if (D_003FA1A8) {
        self->fC = FUN_0019c268(11.2f);
        self->f10 = FUN_0019c268(14.400001f);
        self->f14 = FUN_0019c268(16.0f);
        self->f18 = FUN_0019c268(17.6f);
    } else {
        self->fC = FUN_0019c268(14.0f);
        self->f10 = FUN_0019c268(18.0f);
        self->f14 = FUN_0019c268(20.0f);
        self->f18 = FUN_0019c268(22.0f);
    }
    line = FUN_0017c778(sizeof(Line));
    line->title = FUN_0017c7a0((FUN_00148758(s) + 1) * 2);
    FUN_001485d0(line->title, s);
    line->text = 0;
    line->y = big ? self->f18 : self->f14;
    line->next = 0;
    self->head = line;
    prev = line;
    for (i = 1; i < count; i++) {
        {
            Any *db = get_db();
            VEnt *e = &db->vt[24];
            char *o = (char *)db + e->delta;

            string_key_make(&key, table);
            name = e->fn(o, &key, i);
        }
        s = text_fmt(get_strings(), name, buf, 0x400, table);
        line = FUN_0017c778(sizeof(Line));
        if (name[2] == 't') {
            line->title = FUN_0017c7a0((FUN_00148758(s) + 1) * 2);
            FUN_001485d0(line->title, s);
            line->text = 0;
        } else {
            line->text = FUN_0017c7a0((FUN_00148758(s) + 1) * 2);
            FUN_001485d0(line->text, s);
            line->title = 0;
        }
        line->y = 0;
        line->next = 0;
        prev->next = line;
        prev = line;
    }
    self->f24 = FUN_0019c1c8(0x16);
    FUN_00118780(self, big);
}
