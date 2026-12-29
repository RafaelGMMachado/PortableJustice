#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; void (*fn)(); } VE;
typedef struct Obj { char pad0[0x52C]; int f52C; char pad530[0x64C - 0x530]; VE *vt; } Obj;
typedef struct Info { int a; int f4; } Info;

extern signed char D_003F7EC8;
extern unsigned char D_003FAC53;
extern signed char D_003F6F38;
extern int D_003FAC4C;
extern int D_003FAC48;
extern int D_003FABF8;
asm(".extern D_003FABF8, 4");
extern signed char D_003F798C;
asm(".extern D_003F798C, 1");
extern signed char D_003F7D52;
asm(".extern D_003F7D52, 1");
extern int D_003F7990;
asm(".extern D_003F7990, 4");
extern int D_003F75B8;
asm(".extern D_003F75B8, 4");
extern int D_003FA230;
extern void *D_003F7AE0;
extern char D_003CEA40[];
extern char D_003CEA58[];
extern char D_00575CD0[];
extern char D_00575D50[];

extern int FUN_0014fd40(void);
extern int FUN_00110318(void);
extern int FUN_0010a648(int);
extern Info *pad_input(int);
extern int FUN_001cd970(int);
extern Info *player_pad_input(int);
extern void pad_read_all(void);
extern signed char player_pad_index(int);
extern int FUN_00189f38(int);
extern void lib_sprintf(char *, const char *, ...);
extern int FUN_0015ebf8(void);
extern Obj *hud_pause_message_show(char *, char *, int);
extern void FUN_0016c900(Obj *, int);
extern void FUN_0016cdc0(Obj *, int, int);
extern void FUN_0016ce28(Obj *, int, int);
extern void FUN_0016ba80(Obj *, int);
extern void FUN_00169160(void);
extern void FUN_0016cca0(Obj *, void (*)(void), int);
extern int FUN_00171380(void *, int);
extern int FUN_0014feb8(void);

void FUN_001691a8(int count)
{
    int sel;
    int i;

    if (D_003F7EC8 != 0 || D_003FAC53 != 0)
        return;
    if (D_003F6F38 != 0) {
        D_003F798C = 0;
        return;
    }
    if ((D_003FAC4C == 0 && D_003FAC48 == 0 && FUN_0014fd40() == 0 && FUN_00110318() == 0
         && FUN_0010a648(D_003FABF8) == 4)
        || FUN_0010a648(D_003FABF8) == 6 || FUN_0010a648(D_003FABF8) == 5)
        return;
    sel = -1;
    if (D_003F7D52 != 0) {
        if (pad_input(0)->f4 == 0)
            sel = 0;
    } else if (D_003F798C == 0) {
        for (i = 0; i < count; i++) {
            if (FUN_001cd970(i) && player_pad_input(i)->f4 == 0) {
                pad_read_all();
                if (player_pad_input(i)->f4 == 0) {
                    sel = i;
                    break;
                }
            }
        }
    }
    if (sel >= 0) {
        lib_sprintf(D_00575CD0, D_003CEA40, FUN_00189f38(player_pad_index(sel)) + 1);
        lib_sprintf(D_00575D50, D_003CEA58, FUN_00189f38(player_pad_index(sel)) + 1);
        D_003FA230 = sel;
        if (FUN_0015ebf8() == 0) {
            if (D_003F798C == 0) {
                Obj *o = hud_pause_message_show(D_00575CD0, D_00575D50, 4);
                if (o != 0) {
                    ((void (*)(void *, int, int))o->vt[19].fn)((char *)o + o->vt[19].delta, 1, 0);
                    FUN_0016c900(o, player_pad_index(sel));
                    FUN_0016cdc0(o, 0x800, 0);
                    FUN_0016ce28(o, 0, 0);
                    FUN_0016ba80(o, 1);
                    FUN_0016cca0(o, FUN_00169160, 0);
                    ((void (*)(void *, int))o->vt[15].fn)((char *)o + o->vt[15].delta, 1);
                    D_003F7990 = o->f52C;
                    D_003F798C = 1;
                    D_003F75B8 = -1;
                }
            } else if (FUN_00171380(D_003F7AE0, D_003F7990) == 0) {
                D_003F798C = 0;
            }
        } else if (FUN_0014fd40() != 0 && FUN_0014feb8() != 0) {
            D_003F798C = 0;
        } else {
            D_003F798C = 1;
        }
    } else if (D_003F798C != 0) {
        if (FUN_0015ebf8() != 0)
            D_003F75B8 = 0;
    }
}
