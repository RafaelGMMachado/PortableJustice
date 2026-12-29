#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; void *(*fn)(void *self, const char *id, const char *src); } VEnt;
typedef struct { VEnt *vtbl; } Texts;

typedef struct {
    char pad00[0x61];
    /* 0x61 */ s8 wrapped;
    char pad62[0x32];
    /* 0x94 */ char *text;
    /* 0x98 */ char *shown;
    /* 0x9C */ u16 *wtext;
    /* 0xA0 */ u16 *wshown;
} EditText;

extern u32 lib_strlen(const char *s);
extern char *lib_strcpy(char *dst, const char *src);
extern s32 lib_strncmp(const char *a, const char *b, s32 n);
extern s32 FUN_00148758(u16 *s);
extern void FUN_001485d0(u16 *d, u16 *s);
extern void *FUN_0017c7a0(s32 size);
extern void FUN_0017c808(void *p);
extern void string_manager_create(void);
extern Texts *D_003F81D0;
extern const char D_003FA7E8[];
extern const char D_003FA7F0[];
extern const char D_003EF258[];
extern const char D_003EF268[];

static inline Texts *texts(void)
{
    if (!D_003F81D0)
        string_manager_create();
    return D_003F81D0;
}

static inline void *lookup(Texts *t, const char *id, const char *src)
{
    VEnt *e = &t->vtbl[3];

    return e->fn((char *)t + e->delta, id, src);
}

/* Troca o texto do campo; com os prefixos de tradução, busca o texto na tabela (16 bits). */
void FUN_0033dea0(EditText *self, const char *s)
{
    u32 n = lib_strlen(s) + 1;

    if (n >= 3 && (!lib_strncmp(s, D_003FA7E8, 2) || !lib_strncmp(s, D_003FA7F0, 2))) {
        u16 *w, *p;
        s32 len;

        if (!lib_strncmp(s, D_003FA7E8, 2))
            w = lookup(texts(), s, D_003EF258);
        else
            w = lookup(texts(), s, D_003EF268);
#ifndef __mips__
        if (!w) /* sem frase: no console, o ponteiro nulo aponta para zeros, um texto vazio */
            w = (u16 *)L"";
#endif
        len = FUN_00148758(w);
        if (self->wtext && FUN_00148758(self->wtext) < len && self->wtext)
            FUN_0017c808(self->wtext);
        self->wtext = FUN_0017c7a0((len + 1) * 2);
        FUN_001485d0(self->wtext, w);
        for (p = self->wtext; *p; p++) {
            if (*p == 13)
                *p = 10;
        }
        if (self->wshown && FUN_00148758(self->wshown) < len && self->wshown)
            FUN_0017c808(self->wshown);
        self->wshown = FUN_0017c7a0((len + 1) * 2);
        FUN_001485d0(self->wshown, self->wtext);
        if (self->text) {
            FUN_0017c808(self->text);
            self->text = 0;
        }
        if (self->shown) {
            FUN_0017c808(self->shown);
            self->shown = 0;
        }
        self->wrapped = 0;
    } else {
        char *p;

        if (self->text && lib_strlen(self->text) < n && self->text)
            FUN_0017c808(self->text);
        self->text = FUN_0017c7a0(n);
        lib_strcpy(self->text, s);
        for (p = self->text; *p; p++) {
            if (*p == 13)
                *p = 10;
        }
        if (self->shown && lib_strlen(self->shown) < n && self->shown)
            FUN_0017c808(self->shown);
        self->shown = FUN_0017c7a0(n);
        lib_strcpy(self->shown, self->text);
        self->wrapped = 0;
    }
}
