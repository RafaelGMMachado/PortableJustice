#include "../include/function_names.h"
#include "../include/common.h"

/* Monta o arquivo de save: cabecalho com os dois jogadores e os blocos de cada sistema. */
#define MISALIGNED(p) (((__SIZE_TYPE__)(p)) & 3)
#define ALIGN4(p) while (MISALIGNED(p)) p++

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Vt {
    char p0[8];
    struct { s16 d, i; V3 *(*f)(void *); } pos;     /* 0x08 */
    char p10[8];
    struct { s16 d, i; s32 (*f)(void *); } ang;     /* 0x18 */
} Vt;
typedef struct Obj { Vt *vt; char p4[0x3D8]; s32 f3DC; } Obj;
typedef struct Player { s8 id; char p1[8]; s8 f9; char pA[0x62]; Obj *obj; char p70[0x48]; } Player;
typedef struct Rec { V3 pos; s16 ang; s16 pE; Player pl; } Rec;
typedef struct Head {
    char name[9];
    s8 id0, id1, b, c, d, e, f;
    s32 f10;
    char p14[0x14];
    Rec rec[2];
} Head;
typedef struct Slot { char name[16]; s8 f10; char p11[5]; s8 f16; char p17[0x1D]; } Slot;

extern char D_00667940[];
extern char D_00575A21[];
extern Player D_006C2D60[];
extern s32 D_003F7604, D_003FABA8, D_003FABF8;
extern Slot D_006D05A0[];
extern char D_003F7EF8[];
extern struct { s32 v[2]; } D_003FABE0;
extern char D_0066B8B0[];

extern void FUN_0019a418(Head *);
extern void *lib_memset(void *, s32, s32);
extern char *lib_strcpy(char *, char *);
extern s32 FUN_0031c4e0(void);
extern void FUN_001663d0(char *);
extern s32 FUN_0019a030(void);
extern s32 lib_strstr(char *, char *);
extern s32 FUN_00171b08(char *);
extern s32 FUN_001ad3a8(char *);
extern s32 FUN_00119930(char *);
extern s32 FUN_0010a658(s32, char *);
extern s32 FUN_00177378(char *);
extern s32 FUN_001cd258(char *);
extern s32 FUN_001109d8(char *);
extern s32 FUN_0019d588(char *);
extern s32 FUN_0019bbd0(char *);
extern s32 FUN_00184750(char *, s32);

static inline Slot *cur(void) { return &D_006D05A0[FUN_0019a030()]; }
static inline V3 *get_pos(Obj *o) { return o->vt->pos.f((char *)o + o->vt->pos.d); }
static inline s32 get_ang(Obj *o) { return o->vt->ang.f((char *)o + o->vt->ang.d); }

void FUN_0019a470(s32 arg0)
{
    Head h;
    V3 pos;
    char *p = D_00667940;
    s32 i;

    FUN_0019a418(&h);
    lib_memset(&h, 0, sizeof(Head));
    lib_strcpy(h.name, D_00575A21);
    h.c = D_003F7604;
    h.id0 = D_006C2D60[0].id;
    h.id1 = D_006C2D60[1].id;
    h.b = D_003FABA8;
    h.d = 0;
    h.e = arg0;
    h.f10 = FUN_0031c4e0();
    FUN_001663d0(h.p14);
    if (FUN_0019a030() != -1 && cur()->f10 == 0
        && lib_strstr(cur()->name, D_003F7EF8) == 0) {
        h.f = cur()->f16;
        if (h.f == 0 && arg0 != 0)
            cur()->f16 = h.f = 1;
    }
    for (i = 0; i < 2; i++) {
        s32 *q = &D_003FABE0.v[i];

        D_006C2D60[i].f9 = 0;
        if (D_006C2D60[*q].obj != 0) {
            pos = *get_pos(D_006C2D60[D_003FABE0.v[i]].obj);
            if (D_006C2D60[D_003FABE0.v[i]].obj->f3DC != 0)
                D_006C2D60[i].f9 = 1;
            h.rec[i].pos = pos;
            h.rec[i].ang = get_ang(D_006C2D60[D_003FABE0.v[i]].obj);
        }
        h.rec[i].pl = D_006C2D60[i];
    }
    D_006C2D60[0].f9 = 0;
    D_006C2D60[1].f9 = 0;
    *(Head *)p = h;
    p += sizeof(Head);
    ALIGN4(p);
    p += FUN_00171b08(p);
    ALIGN4(p);
    p += FUN_001ad3a8(p);
    ALIGN4(p);
    p += FUN_00119930(p);
    ALIGN4(p);
    p += FUN_0010a658(D_003FABF8, p);
    ALIGN4(p);
    p += FUN_00177378(p);
    ALIGN4(p);
    p += FUN_001cd258(p);
    ALIGN4(p);
    p += FUN_001109d8(p);
    ALIGN4(p);
    p += FUN_0019d588(p);
    ALIGN4(p);
    p += FUN_0019bbd0(p);
    ALIGN4(p);
    FUN_00184750(D_0066B8B0, 0x88B8);
}
