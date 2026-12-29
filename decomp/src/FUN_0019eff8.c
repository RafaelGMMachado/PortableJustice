/* Monta a tabela de numeros dos cinco poderes do jogador a partir do banco de dados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 power; s32 level; } Slot;
typedef struct { u8 pad0[0x8C]; Slot slot[5]; u8 padB4[4]; } Player;
typedef struct { s32 power; s32 f4; f32 value[26]; } Entry;
typedef struct { Entry e[6]; } Table;
typedef struct { u8 pad[0x102]; char name[1]; } Power;
typedef struct { u8 pad[0x368]; s32 player; } Self;

extern Obj *D_003F7540;
extern Player D_006C2D60[];
extern Table D_006EAC00[];
extern char D_003D2F40[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern Power *FUN_0019f950(s32);
extern void *lib_memset(void *dst, s32 v, s32 n);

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

static inline const char *column(Str *a, s32 i)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[25];
    char *p = (char *)o + e->delta;

    str_init(a, D_003D2F40);
    return ((const char *(*)(void *, Str *, s32))e->fn)(p, a, i);
}

static inline s32 has(Str *a, Str *pb, Str *pc, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[15];
    char *p = (char *)o + e->delta;
    Str *b, *c;

    str_init(a, D_003D2F40);
    b = pb;
    str_init(b, row);
    c = pc;
    str_init(c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c);
}

static inline f32 query(const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, D_003D2F40);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

void FUN_0019eff8(Self *self)
{
    Player *pl;
    Table *t;
    Str s0, s1, s2;
    s32 i, j;

    lib_memset(&D_006EAC00[self->player], 0, sizeof(Table));
    t = &D_006EAC00[self->player];
    pl = &D_006C2D60[self->player];
    for (i = 0; i < 5; i++) {
        s32 id = pl->slot[i].power;

        t->e[i].power = id;
        if (id) {
            const char *name = FUN_0019f950(id)->name;

            for (j = 0; j < 26; j++) {
                const char *col = column(&s0, j);


                if (has(&s0, &s1, &s2, name, col))
                    (&t->e[i])->value[j] = query(name, col);
                else
                    (&t->e[i])->value[j] = 0.0f;
            }
        }
    }
}
