/* Soma, para um atributo, o bonus dos itens da entrada (jogador, slot). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { u8 count; u8 pair[5][2]; } Entry;
typedef struct { Entry entry[10]; u8 pad[10]; } Row;

extern Obj *D_003F7540;
extern Row D_003A5CF4[];
extern const char *D_003A6440[];
extern char D_003F8288[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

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

f32 FUN_001ac7d0(s32 player, s32 slot, u8 attr, const char *name)
{
    Row *row = &D_003A5CF4[player];
    Entry *entry = &row->entry[slot];
    f32 total = 0.0f;
    s32 i;

    for (i = 0; i < entry->count; i++) {
        if (entry->pair[i][0] == attr) {
            const char *item = D_003A6440[entry->pair[i][1]];
            Str a, b, c;
            s32 found;

            {
                Obj *o = datamgr();
                struct VEnt *e = &o->vt[15];
                char *self = (char *)o + e->delta;

                string_key_make(&a, name);
                string_key_make(&b, item);
                string_key_make(&c, D_003F8288);
                found = ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &a, &b, &c);
            }
            if (found) {
                Obj *o = datamgr();
                struct VEnt *e = &o->vt[10];
                char *self = (char *)o + e->delta;
                Str d, f, g;

                str_init(&d, name);
                str_init(&f, item);
                str_init(&g, D_003F8288);
                total += ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &d, &f, &g);
            }
        }
    }
    return total;
}
