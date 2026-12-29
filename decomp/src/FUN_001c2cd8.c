/* Escolhe os personagens dos jogadores a partir da fase ou da equipe. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FABF0, 4");

struct VEnt { s16 delta; s16 index; void *(*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 w[4]; } Str;
typedef struct { s32 id; char pad[0xB8 - 4]; } Player;
typedef struct { char *s[16]; } Names;
typedef struct { char *s[2]; } Keys;

extern Obj *D_003F7540;
extern Names D_003D7620;
extern Keys D_003F87F8[];
extern char D_003D7660[], D_003F8800[], D_003F8808[], D_00575A21[];
extern s32 D_003F75AC, D_003FABF0;
extern s32 D_004BFEC0[][2][4];
extern Player D_006C2D60[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *, const char *);
extern s32 lib_strcasecmp(const char *, const char *);
extern void FUN_001cd4b0(s32, s32);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void *query(s32 off, Str *a, Str *b, Str *c, const char *k1, const char *k2, const char *k3)
{
    Obj *o = datamgr();
    struct VEnt *e = (struct VEnt *)((char *)o->vt + off);
    char *self = (char *)o + e->delta;

    string_key_make(a, k1);
    string_key_make(b, k2);
    string_key_make(c, k3);
    return e->fn(self, a, b, c);
}

/* consulta com os textos construidos no corpo: os enderecos ficam em registradores */
#define QUERY(off, a, b, c, k1, k2, k3) ({ \
    Obj *o_ = datamgr(); \
    struct VEnt *e_ = (struct VEnt *)((char *)o_->vt + (off)); \
    char *self_ = (char *)o_ + e_->delta; \
    FUN_001a74d8(a, k1); \
    FUN_001a74d8(b, k2); \
    FUN_001a74d8(c, k3); \
    e_->fn(self_, a, b, c); })

void FUN_001c2cd8(void)
{
    Names names = D_003D7620;
    Keys keys = D_003F87F8[0];
    Str a, b, c, d, e, f, g, h, k;
    s32 team = -1;
    s32 i;

    if (QUERY(0x78, &a, &b, &c, D_003D7660, D_00575A21, D_003F8800))
        team = 0;
    else if (QUERY(0x78, &d, &e, &f, D_003D7660, D_00575A21, D_003F8808))
        team = (s32)(__SIZE_TYPE__)query(0x58, &g, &h, &k, D_003D7660, D_00575A21, D_003F8808);
    for (i = 0; i < 2; i++) {
        char *name = 0;

        if (team != -1) {
            if (D_003F75AC != 0) {
                if (D_003FABF0 == 2)
                    D_006C2D60[i].id = D_004BFEC0[team][i][0];
                else
                    D_006C2D60[i].id = D_004BFEC0[team][0][i];
            } else {
                D_006C2D60[i].id = D_004BFEC0[team][i][0];
            }
            if (i != 0 && D_006C2D60[0].id == D_006C2D60[1].id)
                D_006C2D60[1].id = 2;
        } else {
            name = names.s[i];
            if (QUERY(0x78, &a, &b, &c, D_003D7660, D_00575A21, keys.s[i]))
                name = query(0x60, &d, &e, &f, D_003D7660, D_00575A21, keys.s[i]);
        }
        if (team == -1)
            D_006C2D60[i].id = i;
        if (name != 0) {
            s32 j = 0;

            while (names.s[j] != 0) {
                if (lib_strcasecmp(name, names.s[j]) == 0) {
                    D_006C2D60[i].id = j;
                    break;
                }
                j++;
            }
        }
        FUN_001cd4b0(i, 1);
    }
}
