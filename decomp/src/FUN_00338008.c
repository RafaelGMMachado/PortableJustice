/* FUN_00338008: preenche os campos de texto de uma tela Flash conforme o comando. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Mgr Mgr;
typedef struct VT {
    char p0[0x18];
    s16 d;
    s16 i;
    char *(*get)(void *, const char *, const char *);   /* 0x18: texto pela chave */
} VT;
struct Mgr { VT *vt; };

extern Mgr *D_003F81D0;
extern s32 D_003F7DF8;
extern s32 D_003FA9A4;
extern s32 D_003FABF0;
extern const char D_003EE300[];
extern const char D_003EE6C0[], D_003EE6E8[];
typedef struct Tab6 { const char *s[6]; } Tab6;
typedef struct Tab3 { const char *s[3]; } Tab3;
extern const Tab6 D_003EE6D0;
extern const Tab3 D_003EE6F8;
extern const char D_003FA3B0[], D_003FA3B8[], D_003FA3F0[];
extern const char D_003FA538[], D_003FA540[], D_003FA548[], D_003FA550[], D_003FA558[], D_003FA560[];
extern const char D_003FA568[], D_003FA570[], D_003FA578[], D_003FA580[], D_003FA588[], D_003FA590[];
extern const char D_003FA598[], D_003FA5A0[], D_003FA5A8[], D_003FA5B0[], D_003FA5B8[], D_003FA5C0[];
extern const char D_003FA5C8[], D_003FA5D0[], D_003FA5D8[], D_003FA5E0[], D_003FA5E8[], D_003FA5F0[];
extern const char D_003FA5F8[], D_003FA610[];

extern void string_manager_create(void);
extern s32 FUN_0019a390(void);
extern void *FUN_00331ad0(void *, const char *, s32);
extern void FUN_00331ef0(void *, const char *, const char *);
extern s32 lib_strcmp(const char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);

static inline Mgr *mgr(void)
{
    if (!D_003F81D0)
        string_manager_create();
    return D_003F81D0;
}

static inline const char *get(Mgr *m, const char *key, const char *def)
{
    return m->vt->get((char *)m + m->vt->d, key, def);
}
#define text(key) get(mgr(), key, D_003EE300)

void flash_command_text(void *self, const char *cmd, const char *arg, s32 value)
{
    union { /* os quatro ramos dividem a mesma regiao da pilha */
        struct { char buf[16]; Tab6 tab; } a;
        struct { char buf[16]; char key[16]; } b;
        struct { Tab3 tab; char pad[4]; char buf[16]; } d;
    } u;
    if (lib_strcmp(cmd, D_003EE6C0) == 0) {
        s32 i;

        u.a.tab = D_003EE6D0;
        for (i = 0; i < 6; i++) {
            void *m;
            lib_sprintf(u.a.buf, D_003FA538, i);
            m = FUN_00331ad0(self, u.a.buf, 0);
            FUN_00331ef0(m, D_003FA3B8, text(u.a.tab.s[i]));
        }
    } else if (lib_strcmp(cmd, D_003FA3F0) == 0) {
        s32 i;

        for (i = 0; i < 6; i++) {
            void *m;
            lib_sprintf(u.b.buf, D_003FA3B0, i);
            m = FUN_00331ad0(self, u.b.buf, 0);
            if (m) {
                lib_sprintf(u.b.key, D_003FA540, i + 1);
                FUN_00331ef0(m, D_003FA3B8, text(u.b.key));
                if (i == 4) {
                    if (D_003FA9A4)
                        FUN_00331ef0(m, D_003FA548, text(D_003FA550));
                    else
                        FUN_00331ef0(m, D_003FA548, text(D_003FA558));
                } else if (i == 5) {
                    if (D_003F7DF8)
                        FUN_00331ef0(m, D_003FA548, text(D_003FA550));
                    else
                        FUN_00331ef0(m, D_003FA548, text(D_003FA558));
                }
            }
        }
    } else if (lib_strcmp(cmd, D_003FA560) == 0) {
        void *m;

        m = FUN_00331ad0(self, D_003FA568, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA570));
        m = FUN_00331ad0(self, D_003FA578, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA580));
        m = FUN_00331ad0(self, D_003FA588, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA590));
        m = FUN_00331ad0(self, D_003FA598, 0);
        if (D_003FABF0 == 1)
            FUN_00331ef0(m, D_003FA3B8, text(D_003FA5A0));
        else
            FUN_00331ef0(m, D_003FA3B8, text(D_003FA5A8));
        m = FUN_00331ad0(self, D_003FA5B0, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA5B8));
        m = FUN_00331ad0(self, D_003FA5C0, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA5C8));
        m = FUN_00331ad0(self, D_003FA5D0, 0);
        FUN_00331ef0(m, D_003FA3B8, text(D_003FA5D8));
        if (FUN_0019a390()) {
            m = FUN_00331ad0(self, D_003FA5E0, 0);
            FUN_00331ef0(m, D_003FA3B8, text(D_003FA5E8));
            m = FUN_00331ad0(self, D_003FA5F0, 0);
            FUN_00331ef0(m, D_003FA3B8, text(D_003FA5F8));
        }
    } else if (lib_strcmp(cmd, D_003EE6E8) == 0) {
        s32 i;

        u.d.tab = D_003EE6F8;
        
        for (i = 0; i < 3; i++) {
            lib_sprintf(u.d.buf, D_003FA610, i);
            FUN_00331ef0(self, u.d.buf, text(u.d.tab.s[i]));
        }
    }
}
