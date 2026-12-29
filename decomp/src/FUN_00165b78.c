/* Consulta o banco de dados: valor float (chave em D_003F7820) do personagem do jogador, se o objeto for um heroi
   com a flag 0x100000 e a tabela tiver a linha; senao devolve 1.0. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Mgr;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s16 off; s16 pad; void *ti; } VT0;
typedef struct { VT0 *vt; } Obj;
typedef struct { u8 pad[0x368]; s32 player; } Heroi;
typedef struct { s32 hero; u8 pad[0xB4]; } Jogador;

extern Mgr *D_003F7540;
extern char D_003CE778[];
extern char D_003F7820[];
extern const char *D_003A6828[];
extern Jogador D_006C2D60[];
extern char Player_type[];
extern char GameObject_type[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s64 actor_get_flags(void *o);
extern Heroi *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline Mgr *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline Heroi *dcast(Obj *p)
{
    VT0 *vt = p->vt;

    return lib_dynamic_cast(vt->ti, Player_type, 1, (char *)p + vt->off, GameObject_type, p);
}

static inline const char *hero_name(Heroi *h)
{
    return D_003A6828[D_006C2D60[h->player].hero];
}

static inline s32 has(Str *a, Str *b, Str *c, Heroi *h)
{
    Mgr *o = datamgr();
    struct VEnt *e = &o->vt[15];
    char *p = (char *)o + e->delta;

    Str *pb, *pc;

    str_init(a, D_003CE778);
    pb = b;
    str_init(pb, D_003F7820);
    pc = c;
    str_init(pc, hero_name(h));
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, pb, pc);
}

static inline f32 query(const char *col)
{
    Mgr *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, D_003CE778);
    str_init(&b, D_003F7820);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

f32 FUN_00165b78(Obj *self)
{
    Str s0, s1, s2;
    Heroi *h;

    if (self) {
        if (actor_get_flags(self) & 0x100000) {
            h = dcast(self);
            if (h) {
                if (has(&s0, &s1, &s2, h))
                    return query(hero_name(h));
            }
        }
    }
    return 1.0f;
}
