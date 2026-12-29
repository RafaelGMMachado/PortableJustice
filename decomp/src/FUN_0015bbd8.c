#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u8 *str; } Name;
typedef struct { void *data; u32 size; u32 capacity; u8 pad0C[8]; } Vec;
typedef struct {
    Name *file;     /* +0 */
    char *name;     /* +4 */
    s32 rows;       /* +8 */
    s32 cols;       /* +0xC */
    Vec rowList;    /* +0x10 */
    Vec colList;    /* +0x24 */
    Vec cells;      /* +0x38 */
    u8 pad4C[4];
    u8 *text;       /* +0x50 */
    u8 *textEnd;    /* +0x54 */
} Category;
typedef struct { s32 type; s32 number; char *text; } Item;
typedef struct { char name[0x20]; f32 time; f32 other; s32 size; s32 mem; } Stat;
typedef struct {
    Obj base;                           /* +0 */
    Vec categories;                     /* +4 */
    u8 pad18[0x44];
    Vec stats;                          /* +0x5C */
    s32 (*filter)(char *, u8 *);        /* +0x70 */
} Self;
typedef struct { u8 *p; } Cursor;
typedef struct { s32 f0; s32 used; s32 pad[6]; } MemState;
typedef struct { u8 pad00[0xC]; s32 count; u8 pad10[0xC]; s32 size; } MemInfo;
typedef struct { u8 data[0x90]; } Timer;

extern Obj *D_003F81D0;
extern s32 D_003F7380;
extern char D_003CC5B8[];
extern char D_003CC5C8[];
extern char D_003CC638[];
extern char D_003CC718[];
extern char D_003CC828[];
extern char D_003CC870[];
extern char D_003CC8A0[];
extern char D_003CC8D0[];

extern Timer *AutoTimer_construct(Timer *t, const char *fmt, ...);
extern f32 FUN_001967e0(Timer *t);
extern void AutoTimer_destroy(Timer *t, s32 flags);
extern void string_manager_create(void);
extern char *FUN_00386338(Cursor *c, s32 *size);
extern char *FUN_00386488(Cursor *c);
extern void *FUN_0017b478(s32 size, const char *tag);
extern Category *FUN_0015e120(void *self, s32 rows, s32 cols);
extern void FUN_00384fd0(Vec *v, Category **value);
extern void FUN_003850d8(Vec *v, char **value);
extern void debug_print(s32 type, const char *message, ...);
extern void FUN_00385198(Vec *v, s32 n);
extern void **FUN_00384ea8(Vec *v, s32 index);
extern void *FUN_00384ee0(Vec *v, u32 index);
extern void FUN_00385208(Vec *v, Item *value);
extern void FUN_0015e1e0(Category *c, s32 flags);
extern void FUN_00385280(Vec *v, u32 index);
extern u8 *FUN_0015b568(Self *self, Category *cat, u8 *buf, u32 *size);
extern void FUN_0015cad0(Self *self, Category *cat, void *cell, void *row, void *col);
extern void FUN_0015afb0(u8 *p, s32 n);
extern void lib_strcpy(char *dst, const char *src);
extern s32 lib_strcmp(const char *a, const char *b);
extern Stat *FUN_00385300(Vec *v, u32 index);
extern void FUN_003853c8(Vec *v, Stat *value);

static inline u32 vec_size(Vec *v)
{
    return v->size;
}

static inline Obj *manager(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline void mem_query(MemState *state, MemInfo **info, const char *tag)
{
    Obj *o = manager();
    struct VEnt *e = &o->vt[16];

    ((void (*)(void *, MemState *, MemInfo **, const char *))e->fn)((char *)o + e->delta, state, info, tag);
}

static inline s32 mem_mode(void)
{
    Obj *o = manager();
    struct VEnt *e = &o->vt[23];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void mem_set_mode(s32 mode)
{
    Obj *o = manager();
    struct VEnt *e = &o->vt[22];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, mode);
}

static inline Name *pool_add(char *str, s32 flag)
{
    Obj *o = manager();
    struct VEnt *e = &o->vt[8];

    return ((Name *(*)(void *, char *, s32))e->fn)((char *)o + e->delta, str, flag);
}

s32 GadsManagerImpl_v1(Self *self, char *file, u8 *data, s32 size)
{
    Timer timer;
    MemState state;
    u16 count[5];
    Stat st;
    char unused[0xF0];
    char *str[3];
    Item item;
    MemInfo *info;
    Cursor cursor;
    s32 length;
    Category *cat;
    u32 used;
    MemState *pstate;
    MemInfo **pinfo;
    s32 total = 0;
    s32 memStart;
    s32 mode;
    Name *fileName;
    u8 *out;
    s32 i;
    u8 *end = data + size;

    AutoTimer_construct(&timer, D_003CC5B8, D_003CC5C8, file);
    /* matching: asm vazio, so da a `end` um 3o dependente no bloco 0; o sched2 passa o addu antes dos lui */
    __asm__("" : "=m"(unused) : "r"(end));
    cursor.p = data;
    info = 0;
    {
        /* mem_query por extenso: os enderecos so sao tomados depois de manager() */
        Obj *o = manager();
        struct VEnt *e = &o->vt[16];

        ((void (*)(void *, MemState *, MemInfo **, const char *))e->fn)((char *)o + e->delta, pstate = &state,
                                                                      pinfo = &info, 0);
    }
    memStart = state.used + info->count * info->size;
    mode = mem_mode();
    do { } while (0);
    __asm__("");
    length = 0;
    count[0] = 0;
    mem_set_mode(0);
    if (cursor.p >= end) {
        AutoTimer_destroy(&timer, 2);
        return 0;
    }
    {
        fileName = pool_add(FUN_00386338(&cursor, &length), 0);
        __builtin_memcpy(count, cursor.p, 2);
        cursor.p += 2;
        out = cursor.p;
        for (i = 0; i < count[0]; i++) {
            s32 extra;
            u8 *start;
            s32 skip = 0;
            s32 valid;
            s32 bits;
            s32 mask;
            s32 k;
            char *name;
            s32 n;
            s32 c;

            start = cursor.p;
            cat = FUN_0015e120(FUN_0017b478(0x58, D_003CC638), 2, 2);
            used = 0;
            *(volatile s32 *)&extra = 0;
            cat->file = fileName;
            name = FUN_00386338(&cursor, 0);
            cat->name = name;
            if (self->filter != 0)
                skip = self->filter(name, fileName->str) ^ 1;
            if (!skip)
                FUN_00384fd0(&self->categories, &cat);
            __builtin_memcpy(&cat->rows, cursor.p, 4);
            cursor.p += 4;
            __builtin_memcpy(&cat->cols, cursor.p, 4);
            cursor.p += 4;
            for (k = 0; k < cat->rows; k++) {
                str[0] = FUN_00386338(&cursor, 0);
                FUN_003850d8(&cat->rowList, str);
            }
            valid = 0;
            for (c = 0; c < cat->cols; c++) {
                name = FUN_00386338(&cursor, 0);

                if (!skip) {
                    s32 type = -1;
                    struct VEnt *e = &self->base.vt[31];
                    /* matching: asm vazio; com ele o lh do deslocamento sai antes do lw da funcao */
                    __asm__("" : "=m"(unused) : "r"(name));

                    if (((s32 (*)(void *, char *, s32 *))e->fn)((char *)self + e->delta, name, &type) != 0 &&
                        type != D_003F7380) {
                        char *none;

                        debug_print(0x800000, D_003CC718, name, cat->name);
                        none = 0;
                        FUN_003850d8(&cat->colList, &none);
                    } else {
                        str[0] = name;
                        FUN_003850d8(&cat->colList, str);
                        valid++;
                    }
                }
            }
            n = 0;
            bits = 0;
            mask = 0x300;
            {
                s32 total_cells = cat->rows * valid;

                if (!skip)
                    FUN_00385198(&cat->cells, total_cells + 2);
            }
            for (; n < cat->rows * cat->cols; n++) {
                s32 empty;
                s32 code;

                item.number = 0;
                item.type = 5;
                item.text = 0;
                empty = 0;
                if (*FUN_00384ea8(&cat->colList, n % cat->cols) == 0)
                    empty = 1;
                if (mask > 0x100) {
                    mask = 3;
                    bits = *cursor.p;
                    cursor.p++;
                }
                code = bits & mask;
                code >>= (n % 4) * 2;
                mask <<= 2;
                switch (code) {
                case 0:
                    item.type = 0;
                    break;
                case 1:
                    item.type = code;
                    __builtin_memcpy(&item.number, cursor.p, 4);
                    cursor.p += 4;
                    break;
                case 2:
                    item.type = code;
                    name = FUN_00386338(&cursor, 0);
                    if (!skip && !empty)
                        item.text = name;
                    break;
                case 3: {
                    char *s;

                    item.type = code;
                    s = FUN_00386488(&cursor);
                    if (!skip && !empty)
                        item.text = s;
                    break;
                }
                default:
                    mem_set_mode(mode);
                    AutoTimer_destroy(&timer, 2);
                    return 0;
                }
                if (!skip && !empty)
                    FUN_00385208(&cat->cells, &item);
            }
            if (skip) {
                total += cursor.p - start;
                cat->rows = 0;
                cat->cols = 0;
                cat->name = 0;
                if (cat != 0)
                    FUN_0015e1e0(cat, 3);
            } else {
                u32 j;

                for (k = cat->cols; k >= 0; k--) {
                    if (*FUN_00384ea8(&cat->colList, k) == 0)
                        FUN_00385280(&cat->colList, k);
                }
                cat->cols = cat->colList.size;
                out = FUN_0015b568(self, cat, out, &used);
                total += (cursor.p - start) - used;
                cat->text = out - used;
                cat->textEnd = out - 1;
                for (j = 0; j < vec_size(&cat->cells); j++) {
                    FUN_0015cad0(self, cat, FUN_00384ee0(&cat->cells, j),
                                 *FUN_00384ea8(&cat->rowList, j / (u32)cat->cols),
                                 *FUN_00384ea8(&cat->colList, j % (u32)cat->cols));
                }
            }
        }
    }
    if (cursor.p - out != total) {
        debug_print(2, D_003CC828, cursor.p, out, cursor.p - out, total);
        debug_print(2, D_003CC870, cursor.p);
        FUN_0015afb0(cursor.p, 0x1388);
        debug_print(2, D_003CC8A0, out);
        FUN_0015afb0(out, 0x1388);
    }
    lib_strcpy(st.name, file);
    st.time = FUN_001967e0(&timer);
    st.other = 0.0f;
    st.size = size;
    mem_query(pstate, pinfo, file);
    st.mem = state.used + info->count * info->size - memStart;
    {
        s32 found = 0;
        u32 n;
        s32 result;

        Vec *list;

        for (n = 0; list = &self->stats, n < list->size; n++) {
            if (lib_strcmp(FUN_00385300(list, n)->name, st.name) == 0) {
                *FUN_00385300(list, n) = st;
                found = 1;
                break;
            }
        }
        if (!found)
            FUN_003853c8(list, &st);
        debug_print(2, D_003CC8D0, st.name, (s32)st.time, (s32)st.other,
                     (s32)(st.other / st.time * 100.0f), st.size / 1024, st.mem / 1024);
        {
            Obj *o = manager();
            struct VEnt *e = &o->vt[22];

            result = size - total;
            ((void (*)(void *, s32))e->fn)((char *)o + e->delta, mode);
        }
        AutoTimer_destroy(&timer, 2);
        return result;
    }
}
