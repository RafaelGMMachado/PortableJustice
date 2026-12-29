/* FUN_001a92b8: busca o texto localizado de um id e expande os marcadores '$' em out (ate max). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef int s64 __attribute__((mode(DI))); typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif

struct VE { s16 d; s16 i; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef s32 (*PF1)(void *, s32);
typedef struct Key { s32 a; s32 b; s32 c; s32 d; } __attribute__((aligned(16))) Key;
typedef struct Res { s32 type; s32 pad; u16 **str; } Res;
typedef Res *(*PF4)(void *, Key *, Key *, Key *);
typedef Res *(*PF5)(void *, Key *, Key *, Key *, s32);
typedef struct List { s32 id[5]; } List;

typedef struct Obj {
    char pad0[0x104];
    s32 key;
    char pad1[0x70C - 0x108];
    u16 text[1];
} Obj;

void string_key_make(Key *, s32);
void gads_manager_create(void);
void FUN_00148600(u16 *, char *);
void debug_print(s32, char *);
void lib_sprintf(char *, char *, char *, s32);
u16 *FUN_001a8080(Obj *, s32, u16 *, char *);
u16 *FUN_001a84e8(Obj *, char *);

extern s64 D_003F8198;
extern s64 D_003F81A0;
extern s64 D_003F81B0;
extern u32 D_003F81A8[];
extern u32 D_003F81B8[];
extern List D_003D4428;
extern char D_003D4440[];
extern char D_003D4470[];
extern char D_003D4480[];
extern s32 D_003F7380;
extern void *D_003F7540;

static inline void cpy7(char *d, const u32 *s)
{
    u32 w = s[0];
    u16 h = ((const u16 *)s)[2];
    u8 c = ((const u8 *)s)[6];
    ((u32 *)d)[0] = w;
    ((u16 *)d)[2] = h;
    d[6] = c;
}

static inline void *mgr_get(void)
{
    if (D_003F7540 == NULL) {
        gads_manager_create();
    }
    return D_003F7540;
}

static inline Res *find4(s32 id, s32 name, s32 root, Key *a, Key *b, Key *c)
{
    char *o = (char *)mgr_get();
    struct VE *e = VENT(o, 0x68);
    o += e->d;
    string_key_make(a, id);
    string_key_make(b, name);
    string_key_make(c, root);
    return ((PF4)e->f)(o, a, b, c);
}

u16 *StringManagerImpl_v4(Obj *self, s32 name, u16 *out, s32 max, s32 id)
{
    List list = D_003D4428;
    union { Key k; char s[16]; s64 q; } a;
    Key b;
    Key c;
    char path[0x200];
    u16 *text = NULL;
    s32 root;
    s32 n;

    if (D_003F7540 == NULL) {
        gads_manager_create();
    }
    {
        char *o = (char *)D_003F7540;
        struct VE *e = VENT(o, 0x100);
        root = ((PF1)e->f)(o + e->d, D_003F7380);
    }
    self->text[0] = 0;
    *out = 0;
    if (root == 0) {
        debug_print(0x800, D_003D4440);
        return NULL;
    }
    if (id != 0) {
        text = (u16 *)find4(id, name, root, &a.k, &b, &c);
        self->key = id;
    } else {
        s32 *p;

        for (p = list.id; *p != 0; p++) {
            char *o = (char *)mgr_get();
            struct VE *e = VENT(o, 0x28);
            Res *r;

            o += e->d;
            string_key_make(&a.k, *p);
            string_key_make(&b, name);
            string_key_make(&c, root);
            r = ((PF5)e->f)(o, &a.k, &b, &c, 1);
            if (r != NULL && r->type == 3) {
                text = *r->str;
                self->key = *p;
                break;
            }
        }
    }
    if (text == NULL) {
        switch (D_003F7380) {
        case 9:
            a.q = D_003F8198;
            break;
        case 10:
            a.q = D_003F81A0;
            break;
        case 7:
            cpy7(a.s, D_003F81A8);
            break;
        case 16:
            a.q = D_003F81B0;
            break;
        case 12:
            cpy7(a.s, D_003F81B8);
            break;
        }
        lib_sprintf(path, D_003D4470, a.s, name);
        FUN_00148600(self->text, path);
        text = self->text;
    }
    n = 0;
    while (*text != 0) {
        if (*text == '$') {
            u16 *end = FUN_001a8080(self, name, text, (char *)self + 0x100);
            if (end != NULL) {
                u16 *w = FUN_001a84e8(self, (char *)self + 0x100);
                if (w == NULL) {
                    FUN_00148600(&out[n], D_003D4480);
                    n += 9;
                } else {
                    for (; *w != 0; w++) {
                        out[n] = *w;
                        if (++n == max) {
                            break;
                        }
                    }
                }
                text = end;
            } else {
                out[n++] = *text++;
            }
        } else {
            out[n] = *text;
            n++;
            text++;
        }
        if (n == max) {
            break;
        }
    }
    out[n] = 0;
    return out;
}
