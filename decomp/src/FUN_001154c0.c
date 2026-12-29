/* Inicio de um novo mundo ("Core start new world"). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6EDC, 4");

struct VEnt { s16 delta; s16 index; void *(*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { f32 x, y, z; } V3;
typedef struct {
    char pad0[0xC];
    f32 cur;
    f32 max;
    char pad14[0xB8 - 0x14];
} Player;
typedef struct { char a[9]; char b[9]; char c[9]; } Names;

extern Obj *D_003F7540;
extern Names D_00575A18;
extern char D_003C9EF8[], D_003C9F10[], D_003C9F30[], D_003C9F40[], D_003C9F50[];
extern char D_003C9F60[], D_003C9F70[], D_003C9F90[];
extern char D_004D5B28[];
extern char D_003F6F10[], D_003F6F18[], D_003F6F20[], D_003F6F28[];
extern s8 D_003F7E90, D_003F8534, D_003FAC50;
extern s32 D_003F7EE8, D_003F75C4, D_003F6EDC;
extern s32 D_003FAC34, D_003F85F8, D_003FABF8;
extern s16 D_003FABBC;
extern struct { s16 v[2]; } D_003FABB8; /* rotacao inicial de cada jogador */
extern V3 D_00575158[];
extern Player D_006C2D60[];

extern void debug_print(s32, const char *, ...);
extern void FUN_0031c410(s32);
extern void FUN_00147e28(const char *, s32);
extern s32 lib_strcmp(const char *, const char *);
extern void lib_strcpy(char *, const char *);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *, const char *);
extern void FUN_001acfa0(void *);
extern void FUN_001a2668(f32);
extern void FUN_001097c0(s32, s32, s32, s32);
extern void FUN_00160d58(char *);
extern s32 FUN_0019a250(void);
extern void *FUN_0017b380(s32);
extern void *Player_construct_001c0d30(void *, V3 *, s32, s32);
extern void FUN_0012c990(void *);
extern s32 FUN_00110318(void);
extern s32 FUN_00148358(const char *);
extern s32 FUN_00179d38(void);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline void fmaxto(f32 *d, f32 v)
{
    if (*d < v)
        *d = v;
}

static inline void v3_ctor(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void *query(s32 off, const char *k1, const char *k2, const char *k3)
{
    Str a, b, c;
    Obj *o = datamgr();
    struct VEnt *e = (struct VEnt *)((char *)o->vt + off);
    char *self = (char *)o + e->delta;

    str_init(&a, k1);
    str_init(&b, k2);
    str_init(&c, k3);
    return e->fn(self, &a, &b, &c);
}

void core_start_new_world(void)
{
    s32 i;

    debug_print(2, D_003C9EF8);
    FUN_0031c410(3);
    D_003F7E90 = 0;
    D_003F8534 = 0;
    D_003FAC50 = 0;
    FUN_00147e28(D_003C9F10, 0x1A7);
    debug_print(2, D_003C9F30);
    if (D_00575A18.b[0] != 0 && D_003F7EE8 == 0 && lib_strcmp(D_00575A18.b, D_00575A18.a) != 0) {
        D_003F75C4 = 1;
        if (query(0x78, D_003C9F40, D_00575A18.a, D_003C9F50) != 0)
            FUN_001acfa0(query(0x60, D_003C9F40, D_00575A18.a, D_003C9F50));
    }
    lib_strcpy(D_00575A18.c, D_00575A18.b);
    lib_strcpy(D_00575A18.b, D_00575A18.a);
    D_00575A18.a[0] = 0;
    lib_strcpy(D_004D5B28, D_00575A18.b);
    FUN_001a2668(0.05f);
    FUN_00147e28(D_003C9F10, 0x1BE);
    FUN_001097c0(D_003FABF8, 1, 0, D_003FABBC);
    FUN_00160d58(D_00575A18.b);
    FUN_00147e28(D_003C9F10, 0x1C4);
    debug_print(2, D_003C9F60, D_003FAC34, D_003F85F8);
    if (D_003FAC34 != 0) {
        for (i = 0; i < D_003F85F8; i++) {
            if (FUN_0019a250() == 0) {
                fmaxto(&D_006C2D60[i].cur, D_006C2D60[i].max);
            }
            if (D_006C2D60[i].cur > 0.0f) {
                V3 pos;
                s16 type;
                void *obj;

                v3_ctor(&pos);
                pos = D_00575158[i];
                type = D_003FABB8.v[i];
                obj = Player_construct_001c0d30(FUN_0017b380(0x838), &pos, type, i);
                if (obj == 0) {
                    debug_print(2, D_003C9F70);
                } else if (lib_strcmp(D_00575A18.b, D_003F6F10) == 0 || lib_strcmp(D_00575A18.b, D_003F6F18) == 0 ||
                           lib_strcmp(D_00575A18.b, D_003F6F20) == 0 || lib_strcmp(D_00575A18.b, D_003F6F28) == 0) {
                    FUN_0012c990(obj);
                }
            }
        }
    }
    if (FUN_0019a250() == 0 && FUN_00110318() == 0 && FUN_00148358(D_003C9F90) == 0)
        FUN_001097c0(D_003FABF8, 0, 0, D_003FABBC);
    if (FUN_00179d38() == 0)
        D_003F6EDC = 0x12C;
}
