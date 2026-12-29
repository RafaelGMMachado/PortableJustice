/* Maquina de estados da troca de heroi. Nomes sao hipoteses.
 * 0 diferencas no watch_diff (-Os -G8); o build byte a byte ainda nao confirmou. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F738C, 1");
asm(".extern D_003F738D, 1");
asm(".extern D_003F73A0, 4");

struct VEnt { s16 delta; s16 index; void *(*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { f32 x, y, z; } V3;
typedef struct { char *name[6]; } Row;
typedef struct {
    s32 hero;
    char pad4[0x6C - 4];
    Obj *actor;
    Obj *extra;
    char pad74[0xB8 - 0x74];
} Player;

extern s8 D_003F738C, D_003F738D;
extern s8 D_003F7BC0[];
extern s8 D_003FAACA;
extern s8 D_00561790[];
extern s16 D_003FAC30[2];
extern s32 D_003F73A0, D_003F85F8, D_003FAACC;
extern char D_003F73A8[], D_003F73B0[], D_003CBB78[];
extern Row D_003A9C20[];
extern Player D_006C2D60[];

extern void FUN_00148d78(s32);
extern void FUN_00148dd0(s32);
extern void FUN_00148dd8(void);
extern s32 FUN_00149a80(s32);
extern void FUN_00160c38(s32);
extern void FUN_00175218(void);
extern void FUN_00175a90(void *);
extern void *FUN_00176b68(void *);
extern void FUN_00176c10(void *, s32);
extern V3 FUN_00182c38(BYREF(V3), s32, s32, s8 *, s32);
extern Obj *FUN_00184158(const char *);
extern void FUN_001a30b0(s32);
extern void FUN_001a5c18(void *);
extern void *FUN_001bf978(char *, s32, s32, s32);
extern void FUN_001c93f8(s32, BYREF(V3), s32, s32, s32);
extern void FUN_00330430(s32);
extern s32 lib_strstr(const char *, const char *);

#define VCALL(o, off) ({ Obj *o_ = (o); struct VEnt *e_ = (struct VEnt *)((char *)o_->vt + (off)); \
    e_->fn((char *)o_ + e_->delta); })
#define VCALL1(o, off, a) ({ Obj *o_ = (o); struct VEnt *e_ = (struct VEnt *)((char *)o_->vt + (off)); \
    e_->fn((char *)o_ + e_->delta, (a)); })

#define RESOLVE(obj, i, name, hero) \
    if ((i) == 0) \
        obj = FUN_001bf978(name, hero, 0, 0); \
    else if (FUN_00378eb8(name, D_003F73A8)) \
        obj = FUN_001bf978(name, hero, 1, 0); \
    else if (FUN_00378eb8(name, D_003F73B0)) \
        obj = FUN_001bf978(name, hero, 2, 0); \
    else \
        obj = name

void hero_swap_update(void)
{
    s32 i;

    switch (D_003F738C) {
    case 0: {
        s32 i;

        if (D_003FAC30[0] <= 0 && D_003FAC30[1] <= 0) {
            for (i = 0; i < D_003FAACA && D_00561790[i] == -1; i++)
                ;
            if (i == D_003FAACA) {
                D_003FAACC = 1;
                return;
            }
        }
        for (i = 0; i < D_003F85F8; i++) {
            if (D_003FAC30[i] < 61) {
                s32 k;

                for (k = 0; k < D_003FAACA; k++) {
                    if (D_00561790[k] != -1) {
                        FUN_00148dd0(i);
                        if (D_006C2D60[i].actor)
                            VCALL1(D_006C2D60[i].actor, 0xA8, 3);
                        if (D_006C2D60[i].extra)
                            VCALL(D_006C2D60[i].extra, 0x18);
                        D_003F738C++;
                        return;
                    }
                }
            }
        }
        break;
    }
    case 1: {
        s32 n = 1;

        i = 1;
        if (D_003A9C20[D_006C2D60[D_003F738D].hero].name[i]) {
            do {
                i++;
                n++;
            } while (D_003A9C20[D_006C2D60[D_003F738D].hero].name[i]);
        }
        for (i = n - 1; i >= 0; i--) {
            char *name = D_003A9C20[D_006C2D60[D_003F738D].hero].name[i];
            void *obj;

            RESOLVE(obj, i, name, D_006C2D60[D_003F738D].hero);
            obj = FUN_00176b68(obj);
            if (obj) {
                FUN_001a5c18(obj);
                if (lib_strstr(name, D_003F73B0))
                    FUN_00330430(D_003F738D);
                FUN_00148d78(1);
                FUN_001a30b0(1);
                FUN_00175a90(obj);
                FUN_001a30b0(0);
                FUN_00148d78(0);
                FUN_00175218();
                break;
            }
        }
        if (i < 0) {
            D_003F73A0 = FUN_00149a80(D_003F738D);
            FUN_00148dd8();
            FUN_00148d78(1);
            D_003F738C++;
        }
        break;
    }
    case 2:
        if (D_003F7BC0[0] == 0) {
            for (i = 0; D_003A9C20[D_003F73A0].name[i]; i++) {
                char *name = D_003A9C20[D_003F73A0].name[i];
                void *res;

                RESOLVE(res, i, name, D_003F73A0);
                asm("" : : "r"(name));
                if (FUN_00176b68(res) == 0) {
                    FUN_00176c10(res, D_003F73A0);
                    break;
                }
            }
            if (D_003A9C20[D_003F73A0].name[i] == 0) {
                FUN_00148d78(0);
                D_003F738C++;
            }
        }
        break;
    case 3: {
        V3 pos;
        s8 found[4];

        D_006C2D60[D_003F738D].hero = D_003F73A0;
        FUN_00160c38(D_003F738D);
        pos = *(V3 *)VCALL(D_006C2D60[(s8)(D_003F738D ^ 1)].actor, 8);
        {
            V3 other;

            other = FUN_00182c38(BYREF_ARG(pos), 0x3C, 0x14, found, 0);
            pos = other;
            if (!found[0]) {
                V3 moved;

                other = *(V3 *)VCALL(FUN_00184158(D_003CBB78), 8);
                moved = FUN_00182c38(BYREF_ARG(other), 0x3C, 0x14, found, 0);
                pos = moved;
                if (!found[0])
                    pos = other;
            }
        }
        FUN_001c93f8(D_003F738D, BYREF_ARG(pos), 0, 2, 8);
        D_003F738C = 0;
        break;
    }
    }
}
