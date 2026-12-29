/* FUN_002561a0: lê dois nomes de arquivo da configuração e carrega os recursos do objeto (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vtbl;
} Obj;

typedef struct {
    s32 w[4];
} Str;

typedef char *(*GetFn)(void *, Str *, Str *, Str *);
typedef void (*IdFn)(void *, s32);
typedef Obj *(*ObjFn)(void *);
typedef Obj **(*RefFn)(void *);
typedef void (*SetFn)(void *, void *);

extern Obj *D_003F7540;
extern char D_003E15A8[];
extern char D_003E15B8[];
extern char D_003E15C8[];
extern char D_003E15D8[];
extern char D_003E1610[];
extern char D_003F9178[];
extern char D_003F9180[];
extern char D_003F9188[];
extern u8 D_003F5A81[];

extern void gads_manager_create(void);
extern void string_key_make(Str *out, char *s);
extern void debug_print(s32 level, char *fmt, ...);
extern void lib_memset(void *dst, s32 c, s32 n);
extern void lib_strcpy(char *dst, char *src);
extern s32 lib_strstr(char *s, char *ext);
extern void lib_strcat(char *dst, char *src);
extern s32 lump_get(char *s);
extern void *FUN_0019d8e0(void);
extern Obj *FUN_0019d9b0(void *mgr, char *path, char *name);
extern void *FUN_00253db8(Obj *self);

static inline Obj *config(void) {
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}

static inline char *config_get(char *section, char *name, char *key) {
    Obj *m = config();
    VE *e = &m->vtbl[12];
    char *t = (char *)m + e->d;
    Str a;
    Str b;
    Str c;

    string_key_make(&a, section);
    string_key_make(&b, name);
    string_key_make(&c, key);
    return ((GetFn)e->f)(t, &a, &b, &c);
}

static inline s32 low(s32 c) {
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

static inline void lower(char *s) {
    for (; *s; s++)
        *s = low(*s);
}

void FUN_002561a0(Obj *self, char *name)
{
    char *model = config_get(D_003E15A8, name, D_003E15B8);
    char *anim = config_get(D_003E15A8, name, D_003E15C8);

    debug_print(0x80, D_003E15D8, name, model ? model : D_003F9178, anim ? anim : D_003F9178);
    {
        char file[0x20];

        lib_memset(file, 0, 0x20);
        if (model) {
            lib_strcpy(file, model);
            lower(file);
            if (!lib_strstr(file, D_003F9180))
                lib_strcat(file, D_003F9180);
            {
                Obj *o = ((ObjFn)self->vtbl[40].f)((char *)self + self->vtbl[40].d);
                VE *e = &o->vtbl[12];
                char *t = (char *)o + e->d;
                ((IdFn)e->f)(t, lump_get(file));
            }
        }
        /* reaproveitar `model` aqui é o que atrasa o `move s2,v0` lá em cima */
        model = file;
        if (anim) {
            char path[0x40];
            Obj *a;
            Obj *o;
            Obj **ref;

            lib_strcpy(path, anim);
            lower(path);
            if (!lib_strstr(path, D_003F9188))
                lib_strcat(path, D_003F9188);
            a = FUN_0019d9b0(FUN_0019d8e0(), path, model);
            o = ((ObjFn)self->vtbl[40].f)((char *)self + self->vtbl[40].d);
            ref = ((RefFn)o->vtbl[2].f)((char *)o + o->vtbl[2].d);
            *ref = a;
            {
                VE *e = &a->vtbl[2];
                char *t = (char *)a + e->d;
                ((SetFn)e->f)(t, FUN_00253db8(self));
            }
            ((SetFn)a->vtbl[4].f)((char *)a + a->vtbl[4].d, D_003E1610);
        }
    }
}
