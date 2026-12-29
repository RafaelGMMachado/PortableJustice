/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FB988, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };
struct E4 { int w0; };

extern int D_003FB988;
extern struct O D_006C7648;
extern struct O D_006C76A0;
extern struct E4 D_006C76F8[4];

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0026a2d8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB988);
            FUN_0018b780(&D_006C7648, 20, 20, 40, 0, 20, 20, 40, 4.838f, 0.0f, 0.0f, 175, 1, 2, 4, 0);
            FUN_0018b780(&D_006C76A0, 50, 50, 100, 100, 170, 200, 250, 1.0f, 10.0f, 0.0f, 0, 1, 1, 7, 0);
            {
                struct E4 *p = D_006C76F8;
                int i;

                for (i = 3; i != -1; i--) {
                    p->w0 = 0;
                    p++;
                }
            }
        } else {
            if (D_006C76F8) {
                struct E4 *p = D_006C76F8 + 4;

                while (p != D_006C76F8) {
                    p--;
                    list_free_all((int **)p);
                }
            }
            FUN_0017c738(&D_003FB988, 2);
        }
    }
}
