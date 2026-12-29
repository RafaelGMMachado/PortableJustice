/* FUN_0033e188: define o texto de um widget. Texto vazio libera os buffers; com keep != 0 nao mexe. O prefixo da
 * string (D_003FA7E8, D_003FA7F8 ou D_003FA800) escolhe a tabela de idioma; no segundo caso cada palavra separada por
 * espaco e procurada em separado e o resultado e montado em 16 bits. Sem prefixo, guarda a string de 8 bits.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
typedef unsigned short wc;

union Key { char c[0x20]; s64 align; };
union Name { char c[0x20]; int align; s64 align8; };
struct Out { int a; int b; };

struct HasEntry { short delta; short pad; int (*fn)(void *, struct Out *, struct Out *, struct Out *); };
struct DbVt { char pad[0x78]; struct HasEntry has; };
struct Db { struct DbVt *vt; };
struct GetEntry { short delta; short pad; wc *(*fn)(void *, const char *, char *); };
struct MgrVt { char pad[0x18]; struct GetEntry get; };
struct Mgr { struct MgrVt *vt; };

struct Obj {
    char pad0[0x60];
    unsigned char b60;
    unsigned char b61;
    char pad62[0x80 - 0x62];
    s64 t80;
    s64 t88;
    char pad90[4];
    void *p94;
    char *narrow;
    void *p9c;
    wc *text;
};

extern const s64 D_003EF258[];
extern const s64 D_003EF280[];
extern const s64 D_003EF290[];
extern struct Db *D_003F7540;
extern struct Mgr *D_003F81D0;
extern const char *D_003FA1E8;
extern const char D_003FA7E8[];
extern const char D_003FA7F8[];
extern const char D_003FA800[];
extern const s64 D_003FA808[];
extern const char D_003FA810[];

extern unsigned int lib_strlen(const char *);
extern char *lib_strcpy(char *, const char *);
extern int lib_strncmp(const char *, const char *, int);
extern char *lib_strchr(const char *, int);
extern void lib_strncat(char *, const char *, int);
extern void lib_memset(void *, int, int);
extern char *lib_strcat(char *, const char *);
extern int FUN_00148758(const wc *);
extern wc *FUN_001485d0(wc *, const wc *);
extern void FUN_00148600(wc *, const char *);
extern void FUN_001486b0(wc *, const wc *);
extern void FUN_00148708(wc *, const char *);
extern struct Out *string_key_make(struct Out *, const char *);
extern void gads_manager_create(void);
extern void string_manager_create(void);
extern void *FUN_0017c7a0(int);
extern void FUN_0017c808(void *);

void FUN_0033e188(struct Obj *o, const char *str, int keep)
{
    o->b60 = 0;
    o->b61 = 0;
    o->t88 = o->t80;
    if (!str || !*str) {
        if (o->narrow) {
            FUN_0017c808(o->narrow);
            o->narrow = 0;
        }
    } else if (!keep) {
        int done = 0;
        int multi = 0;
        unsigned int len = lib_strlen(str);

        if (len >= 3) {
            union Name name;
            const char *cur = str;

            if (!lib_strncmp(cur, D_003FA7E8, 2)) {
                done = 1;
                __builtin_memcpy(&name, D_003EF258, 14);
            } else if (!lib_strncmp(str, D_003FA7F8, 2)) {
                done = 1;
                multi = 1;
            } else if (!lib_strncmp(str, D_003FA800, 3)) {
                char *q = lib_strchr(str, 0x2C);
                char *end;

                done = 1;
                cur = q + 1;
                __builtin_memcpy(&name, D_003FA808, 5);
                end = q - 4;
                lib_strncat(name.c, str + 4, end - str);
            }
            if (done) {
                wc *w;
                wc wbuf[0x400];

                lib_memset(wbuf, 0, 0x800);
                if (multi) {
                    union Key key;
                    char lang[3];
                    struct Out a;
                    char *sp;
                    int len2;
                    struct Mgr *mgr;

                    lib_memset(lang, 0, 3);
                    for (;;) {
                        sp = lib_strchr(cur, 0x20);
                        if (sp) {
                            struct Out b, c;
                            struct HasEntry *e;
                            char *this;

                            *sp = 0;
                            len2 = lib_strlen(cur);
                            if (len2 < 7) {
                                __builtin_memcpy(&key, D_003EF280, 14);
                            } else {
                                lang[0] = cur[3];
                                if (len2 >= 8)
                                    lang[1] = cur[4];
                                lib_memset(key.c, 0, 0x20);
                                __builtin_memcpy(&key, D_003EF290, 11);
                                lib_strcat(key.c, lang);
                            }
                            if (!D_003F7540)
                                gads_manager_create();
                            this = (char *)D_003F7540;
                            e = &((struct Db *)this)->vt->has;
                            this += e->delta;
                            string_key_make(&a, key.c);
                            string_key_make(&b, cur);
                            string_key_make(&c, D_003FA1E8);
                            if (e->fn(this, &a, &b, &c)) {
                                if (!D_003F81D0)
                                    string_manager_create();
                                mgr = D_003F81D0;
                                w = mgr->vt->get.fn((char *)mgr + mgr->vt->get.delta, cur, key.c);
                                if (w)
                                    FUN_001486b0(wbuf, w);
                                else
                                    FUN_00148708(wbuf, cur);
                            } else {
                                FUN_00148708(wbuf, cur);
                            }
                            FUN_00148708(wbuf, D_003FA810);
                            *sp = 0x20;
                            cur = sp + 1;
                            continue;
                        }
                        {
                            struct Out b, c;
                            struct HasEntry *e;
                            char *this;

                            len2 = lib_strlen(cur);
                            if (len2 < 7) {
                                __builtin_memcpy(&key, D_003EF280, 14);
                            } else {
                                lang[0] = cur[3];
                                if (len2 >= 8)
                                    lang[1] = cur[4];
                                lib_memset(key.c, 0, 0x20);
                                __builtin_memcpy(&key, D_003EF290, 11);
                                lib_strcat(key.c, lang);
                            }
                            if (!D_003F7540)
                                gads_manager_create();
                            this = (char *)D_003F7540;
                            e = &((struct Db *)this)->vt->has;
                            this += e->delta;
                            string_key_make(&a, key.c);
                            string_key_make(&b, cur);
                            string_key_make(&c, D_003FA1E8);
                            if (e->fn(this, &a, &b, &c)) {
                                if (!D_003F81D0)
                                    string_manager_create();
                                mgr = D_003F81D0;
                                w = mgr->vt->get.fn((char *)mgr + mgr->vt->get.delta, cur, key.c);
                                if (w)
                                    FUN_001486b0(wbuf, w);
                                else
                                    FUN_00148708(wbuf, cur);
                            } else
                                FUN_00148708(wbuf, cur);
                        }
                        break;
                    }
                } else {
                    struct Mgr *mgr;

                    if (!D_003F81D0)
                        string_manager_create();
                    mgr = D_003F81D0;
                    w = mgr->vt->get.fn((char *)mgr + mgr->vt->get.delta, cur, name.c);
                    if (w)
                        FUN_001485d0(wbuf, w);
                    else
                        FUN_00148600(wbuf, cur);
                }
                if (wbuf[0]) {
                    int n = FUN_00148758(wbuf);
                    wc *p;

                    if (!o->text || FUN_00148758(o->text) < n) {
                        if (o->text)
                            FUN_0017c808(o->text);
                        o->text = FUN_0017c7a0((n + 1) * 2);
                        asm("" : : "r"(n));
                    }
                    for (p = wbuf; *p; p++)
                        if (*p == 0xD)
                            *p = 0xA;
                    FUN_001485d0(o->text, wbuf);
                    if (o->p94) {
                        FUN_0017c808(o->p94);
                        o->p94 = 0;
                    }
                    if (o->narrow) {
                        FUN_0017c808(o->narrow);
                        o->narrow = 0;
                    }
                } else {
                    done = 0;
                }
            }
        }
        if (done)
            return;
        if (!o->narrow) {
            o->narrow = FUN_0017c7a0(len + 1);
        } else if (lib_strlen(o->narrow) < len) {
            if (o->narrow)
                FUN_0017c808(o->narrow);
            o->narrow = FUN_0017c7a0(len + 1);
        }
        lib_strcpy(o->narrow, str);
        if (o->p9c) {
            FUN_0017c808(o->p9c);
            o->p9c = 0;
        }
    } else {
        return;
    }
    if (o->text) {
        FUN_0017c808(o->text);
        o->text = 0;
    }
}
