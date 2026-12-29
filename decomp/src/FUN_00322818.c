/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBF90, 4");
asm(".extern D_003FBF94, 4");
asm(".extern D_003FBF98, 4");
asm(".extern D_003FBF9C, 4");
asm(".extern D_003FBFA0, 4");
asm(".extern D_003FBFA8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBF90;
extern float D_003FBF94;
extern float D_003FBF98;
extern float D_003FBF9C;
extern float D_003FBFA0;
extern int *D_003FBFA8;
extern struct O D_006D1668;
extern struct O D_006D16C0;
extern struct O D_006D1718;
extern struct O D_006D1770;
extern struct O D_006D17C8;
extern struct O D_006D1820;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00322818(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBF90);
            D_003FBF94 = 360.0f;
            D_003FBF98 = 132.0f;
            D_003FBF9C = 48.0f;
            D_003FBFA0 = 84.0f;
            D_003FBFA8 = 0;
            FUN_0018b780(&D_006D1668, 128, 128, 128, 101, 128, 128, 128, 93.0f, 120.0f, 0.0f, 0, 3, 0, 2, 0);
            FUN_0018b780(&D_006D16C0, 128, 128, 128, 101, 128, 128, 128, 100.0f, 100.0f, -4.0f, 0, 3, 0, 2, 0);
            FUN_0018b780(&D_006D1718, 200, 90, 20, 76, 100, 100, 150, 60.0f, 60.0f, 0.0f, 0, 1, 2, 6, 0);
            FUN_0018b780(&D_006D1770, 200, 90, 20, 30, 100, 100, 150, 60.0f, 60.0f, 0.0f, 0, 1, 0, 6, 0);
            FUN_0018b780(&D_006D17C8, 220, 20, 0, 150, 220, 20, 0, 15.0f, 15.0f, 0.0f, 150, 2, 1, 8, 0);
            FUN_0018b780(&D_006D1820, 255, 255, 255, 255, 255, 255, 255, 30.0f, 0.0f, 0.0f, 255, 0, 1, 8, 0);
        } else {
            list_free_all(&D_003FBFA8);
            FUN_0017c738(&D_003FBF90, 2);
        }
    }
}
