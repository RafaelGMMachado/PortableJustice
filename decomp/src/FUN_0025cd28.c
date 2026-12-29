/* FUN_0025cd28: comando ActorTargetSetByParam: ator alvo pelo parâmetro "targetN". Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico: ator do handle ou um componente dele. */
typedef struct Obj {
    VEnt *vt;       /* 0x00 */
    u8 pad04[0x28];
    char *name;     /* 0x2C */
} Obj;
typedef struct Handle {
    Obj *p;
} __attribute__((aligned(16))) Handle;

typedef Obj *(*GetFn)(void *);
typedef void (*PtrFn)(void *, void *);
/* Prefixo do nome do parâmetro, copiado em pedaços alinhados. */
typedef struct Prefix {
    s32 w;
    u16 h;
    u8 b;
} Prefix;
typedef union Key {
    char s[0x10];
    Prefix p;
} Key;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern char *lib_itoa(s32 v, char *out, s32 base);
extern char *lib_strcat(char *dst, const char *src);
extern char *FUN_001889d8(Obj *o, char *name, s32 index);
extern void debug_print(s32 level, const char *fmt, ...);
extern Obj *FUN_00184158(char *name);
extern const Prefix D_003F9240[];  /* "target" */
extern const char D_003E1AD8[];
extern const char D_003E1B10[];

/* Construtor do handle: zera e resolve o id. */
static inline void handle_open(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((GetFn)e->f)((char *)o + e->d);
}

/* Componente de alvo do ator. */
static inline Obj *target_of(Handle *h)
{
    return vget(vget(vget(FUN_00393d48(h), 36), 9), 6);
}

static inline void vsetp(Obj *o, s32 n, void *v)
{
    VEnt *e = &o->vt[n];
    ((PtrFn)e->f)((char *)o + e->d, v);
}

s32 FUN_0025cd28(void *ctx, s32 *args)
{
    Handle h;
    Key key;
    char num[0x10];

    handle_open(&h, args[1]);
    if (h.p != 0 && args[2] >= 0 && args[2] < 100) {
        char *val;

        key.p.w = D_003F9240[0].w;
        key.p.h = D_003F9240[0].h;
        key.p.b = D_003F9240[0].b;
        lib_itoa(args[2], num, 10);
        lib_strcat(key.s, num);
        val = FUN_001889d8(FUN_00393d48(&h), key.s, 0);
        if (val != 0) {
            Obj *t = FUN_00184158(val);

            if (t != 0) {
                vsetp(target_of(&h), 5, t);
            } else {
                const char *fmt = D_003E1AD8;

                debug_print(4, fmt, FUN_00393d48(&h)->name, val);
            }
        } else {
            const char *fmt = D_003E1B10;

            debug_print(4, fmt, FUN_00393d48(&h)->name, key.s);
        }
    }
    return 0;
}
