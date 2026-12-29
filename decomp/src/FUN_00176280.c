#include "../include/function_names.h"
typedef struct Ent { char name[0x10]; int a; int b; char pad[8]; } Ent;
typedef struct Tbl { Ent e[1000]; int n; } Tbl;
extern Tbl *D_003F7BB4;
extern char D_003F7BC8[];
extern unsigned char D_003F5A81[];
extern int lib_sprintf(char *, const char *, ...);
extern int lib_strcmp(char *, Ent *);
asm(".extern D_003F7BB4, 4");

static inline int up(int c) { return (D_003F5A81[c] & 2) ? c - 0x20 : c; }
static inline void upstr(char *p) { for (; *p; p++) *p = up(*p); }
/* Procura um arquivo pelo nome (em maiúsculas) na tabela do disco; devolve setor e tamanho.
   O 4o argumento é passado por todos os chamadores e não é usado. Nomes são hipóteses. */
int disc_find_file(const char *arg, int *outa, int *outb, int unused)
{
    char buf[0x50];
    char *p;
    int i;
    lib_sprintf(buf, D_003F7BC8, arg);
    upstr(buf);
    i = 0;
    while (i < D_003F7BB4->n) {
        if (lib_strcmp(buf, &D_003F7BB4->e[i]) == 0) {
            break;
        }
        i++;
    }
    if (i == D_003F7BB4->n) {
        return 0;
    }
    if (outa != 0) {
        *outa = D_003F7BB4->e[i].a;
    }
    if (outb != 0) {
        *outb = D_003F7BB4->e[i].b;
    }
    return 1;
}
