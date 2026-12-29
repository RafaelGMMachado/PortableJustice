/* Devolve, como texto, a propriedade de um clipe do Flash (GetProperty). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct {
    /* 0x00 */ f32 *x;
    /* 0x04 */ f32 *y;
    /* 0x08 */ f32 *xscale;
    /* 0x0C */ f32 *yscale;
    /* 0x10 */ f32 *alpha;
    /* 0x14 */ f32 *rotation;
    /* 0x18 */ char *name;
} Override;

typedef struct {
    char pad00[0x44];
    /* 0x44 */ f32 x;
    /* 0x48 */ f32 y;
} Place;

typedef struct Clip {
    char pad00[0x54];
    /* 0x54 */ u16 totalFrames;
    /* 0x56 */ u16 framesLoaded;
    /* 0x58 */ u16 frame;
    char pad5A[0x2A];
    /* 0x84 */ struct Clip *parent;
    char pad88[0xC];
    /* 0x94 */ Override *over;
    char pad98[0x1C];
    /* 0xB4 */ s32 visible;
    char padB8[4];
    /* 0xBC */ Place *place;
    /* 0xC0 */ char *name;
} Clip;

extern char D_006D54D0[];
extern char D_003FA258[]; /* "%d" */
extern char D_003FA260[]; /* "/" */
extern char D_003FA268[]; /* "%g" */
extern char D_003FA270[]; /* "%f" */
extern char D_003FA278[]; /* "100" */
extern char D_003FA280[]; /* "0.000" */
extern char D_003EDAE8[];

extern s32 lib_sprintf(char *, const char *, ...);
extern char *lib_strcat(char *, const char *);
extern char *lib_strcpy(char *, const char *);
extern void *lib_memset(void *, s32, u32);
extern f64 lib_fptodp(f32 v);
extern void debug_print(s32, const char *, ...);

/* O jogo usa a instrução em asm, não o builtin; no port, o equivalente. */
static inline f32 fabs_s(f32 v)
{
#ifdef __mips__
    f32 r;

    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
#else
    return __builtin_fabsf(v);
#endif
}

/* Número sem casas decimais quando ele é inteiro. */
static inline char *number_g(f32 v, s32 i, f32 a)
{
    if (a > 0.0001f)
        lib_sprintf(D_006D54D0, D_003FA268, lib_fptodp(v));
    else
        lib_sprintf(D_006D54D0, D_003FA258, i);
    return D_006D54D0;
}

static inline char *number_f(f32 v, s32 i, f32 a)
{
    if (a > 0.0001f)
        lib_sprintf(D_006D54D0, D_003FA270, lib_fptodp(v));
    else
        lib_sprintf(D_006D54D0, D_003FA258, i);
    return D_006D54D0;
}

/* `diff` é uma variável só para a função toda: é o que a deixa no mesmo registrador em todos os casos. */
#define NUMBER(print, value)              \
    {                                     \
        f32 v = (value);                  \
        s32 i = EE_INT(v);                   \
                                          \
        diff = v - (f32)i;                \
        return print(v, i, fabs_s(diff)); \
    }

char *flash_get_property(Clip *self, s32 prop)
{
    f32 diff;

    switch (prop) {
    case 4:
        lib_sprintf(D_006D54D0, D_003FA258, self->frame + 1);
        return D_006D54D0;
    case 5:
        lib_sprintf(D_006D54D0, D_003FA258, self->totalFrames);
        return D_006D54D0;
    case 7:
        lib_sprintf(D_006D54D0, D_003FA258, self->visible != 0);
        return D_006D54D0;
    case 12:
        lib_sprintf(D_006D54D0, D_003FA258, self->framesLoaded);
        return D_006D54D0;
    case 11:
    {
        char *name = self->name;

        if (name) {
            char path[8][32];
            s32 n;
            s32 i;

            *(u16 *)path[0] = *(u16 *)D_003FA260;
            n = 1;
            lib_strcat(path[0], name);
            self = self->parent;
            {
                char *p = path[1];
                char *s;

            next:
                if (self) {
                    s = self->name;
                    if (s) {
                        __builtin_memcpy(p, D_003FA260, 2);
                        lib_strcat(p, s);
                        n++;
                        p += 32;
                        self = self->parent;
                        goto next;
                    }
                }
            }
            lib_memset(D_006D54D0, 0, 128);
            for (i = n - 1; i >= 0; i--)
                lib_strcat(D_006D54D0, path[i]);
            return D_006D54D0;
        }
        break;
    }
    }
    D_006D54D0[0] = 0;
    switch (prop) {
    case 0:
        if (self->over && self->over->x)
            NUMBER(number_g, *self->over->x);
#ifndef __mips__
        /* Sem lugar na tela, o console lê o endereço 0x48; no PC, isso cairia. */
        if (!self->place)
            NUMBER(number_g, 0.0f);
#endif
        NUMBER(number_g, self->place->x);
    case 1:
        if (self->over && self->over->y)
            NUMBER(number_g, *self->over->y);
#ifndef __mips__
        if (!self->place)
            NUMBER(number_g, 0.0f);
#endif
        NUMBER(number_g, self->place->y);
    case 2:
        if (self->over && self->over->xscale)
            NUMBER(number_f, *self->over->xscale);
        return D_003FA278;
    case 3:
        if (self->over && self->over->yscale)
            NUMBER(number_f, *self->over->yscale);
        return D_003FA278;
    case 6:
        if (self->over && self->over->alpha)
            NUMBER(number_f, *self->over->alpha);
        return D_003FA278;
    case 10:
        if (self->over && self->over->rotation) {
            lib_sprintf(D_006D54D0, D_003FA270, lib_fptodp(*self->over->rotation));
            return D_006D54D0;
        }
        return D_003FA280;
    case 13:
        if (self->over && self->over->name) {
            lib_strcpy(D_006D54D0, self->over->name);
            return D_006D54D0;
        }
        return self->name;
    default:
        debug_print(0x40000, D_003EDAE8);
        return 0;
    }
}
