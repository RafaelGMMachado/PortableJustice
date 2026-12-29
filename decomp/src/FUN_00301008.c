/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBD90, 4");
asm(".extern D_003FBD94, 4");
asm(".extern D_003FBD98, 4");
asm(".extern D_003FBDA0, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBD90;
extern float D_003FBD94;
extern float D_003FBD98;
extern struct O D_006CCC20;
extern struct O D_006CCC78;
extern struct O D_006CCCD0;
extern struct O D_006CCD28;
extern struct O D_006CCD80;
extern struct O D_006CCDD8;
extern struct O D_006CCE30;
extern struct O D_006CCE88;
extern struct O D_006CCEE0;
extern struct O D_006CCF38;
extern int *D_003FBDA0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00301008(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBD90);
            D_003FBD94 = 48.0f;
            D_003FBD98 = 84.0f;
            FUN_0018b780(&D_006CCC20, 32, 52, 128, 20, 32, 52, 128, 40.0f, 30.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CCC78, 149, 320, 0, 13, -64, 0, 320, 40.0f, 40.0f, 0.0f, 40, 1, 1, 9, 0);
            FUN_0018b780(&D_006CCCD0, 149, 320, 0, 13, -64, 0, 320, 80.0f, 80.0f, 0.0f, 40, 1, 1, 9, 0);
            FUN_0018b780(&D_006CCD28, 32, 52, 128, 45, 32, 52, 128, 40.0f, 30.0f, 0.0f, 0, 1, 2, 9, 0);
            FUN_0018b780(&D_006CCD80, 0, 0, 0, 200, 0, 0, 0, 55.0f, 55.0f, 0.0f, 200, 0, 0, 6, 0);
            FUN_0018b780(&D_006CCDD8, 0, 0, 0, 200, 0, 0, 0, 4.0f, 4.0f, 0.0f, 200, 0, 0, 6, 0);
            FUN_0018b780(&D_006CCE30, 128, 128, 128, 19, 128, 128, 128, 40.0f, 30.0f, 0.0f, 0, 0, 2, 9, 0);
            FUN_0018b780(&D_006CCE88, 255, 0, 0, 200, 255, 0, 0, 55.0f, 55.0f, 0.0f, 200, 0, 0, 6, 0);
            FUN_0018b780(&D_006CCEE0, 255, 0, 0, 200, -50, -50, -50, 70.0f, 70.0f, 0.0f, 0, 1, 0, 6, 0);
            FUN_0018b780(&D_006CCF38, 255, 255, 0, 100, -50, -50, -50, 50.0f, 50.0f, 0.0f, 0, 1, 1, 6, 0);
            D_003FBDA0 = 0;
        } else {
            list_free_all(&D_003FBDA0);
            FUN_0017c738(&D_003FBD90, 2);
        }
    }
}
