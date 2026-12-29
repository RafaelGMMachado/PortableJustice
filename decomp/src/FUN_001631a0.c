/* FUN_001631a0: monta o nome do som de voz do jogador (sorteado) e toca-o na posicao.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Player {
    s32 state; /* 0x00 */
    char pad4[0x68];
    Obj *obj;  /* 0x6C */
    char pad70[0x48];
} Player;

extern Player D_006C2D60[];
extern struct { u32 seed; } D_003F7278;
extern char D_003F77D0[];
extern char D_003F77D8[];
extern char D_003F77E0[];
extern char D_003F77E8[];
extern char D_003CE408[];
extern char D_003CE418[];
extern char D_003CE430[];
extern char D_003CE448[];
extern struct { s8 id[4]; } D_003FAC70;
extern char *D_003A5550[];

extern void *Power_EffectShapeShift_type(void);
extern s32 lib_sprintf(char *dst, const char *fmt, ...);
extern void debug_print(s32 level, char *fmt, ...);
extern void *lump_get_entry(char *group, char *name, s32 warn);
extern s32 FUN_001a4640(void *snd, V3 *pos, f32 vol);

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

void FUN_001631a0(s32 who, BYREF_PARAM(V3, pos), s32 flag) { BYREF_LOCAL(V3, pos)
    V3 *pp = &pos;
    char name[0x80];
    char path[0x20];
    char *sfx;
    char *line;

    if (who == 0)
        sfx = D_003F77D8;
    else
        sfx = D_003F77E0;

    if (D_006C2D60[who].state == 1) {
        Obj *o = D_006C2D60[who].obj;
        VEnt *e = &o->vt[42];
        Obj *o2 = ((Obj * (*)(void *)) e->fn)((char *)o + e->delta);
        VEnt *e2 = &o2->vt[4];

        if (((s32 (*)(void *, void *))e2->fn)((char *)o2 + e2->delta, Power_EffectShapeShift_type()) != 0)
            sfx = D_003F77E8;
    }

    if (flag != 0) {
        lib_sprintf(name, D_003CE418, sfx, rnd() & 3);
        line = D_003F77D0;
    } else {
        lib_sprintf(name, D_003CE430, sfx, D_003A5550[D_003FAC70.id[who]], rnd() & 3);
        line = D_003A5550[D_003FAC70.id[who]];
    }
    lib_sprintf(path, D_003CE408, line);
    debug_print(8, D_003CE448, path, name);
    FUN_001a4640(lump_get_entry(path, name, 1), pp, 1.0f);
}
