/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBC10, 4");
asm(".extern D_003FBC14, 4");
asm(".extern D_003FBC18, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };
struct E4 { int w0; };

extern int D_003FBC10;
extern float D_003FBC14;
extern float D_003FBC18;
extern struct O D_006CB890;
extern struct O D_006CB8E8;
extern struct O D_006CB940;
extern struct O D_006CB998;
extern struct O D_006CB9F0;
extern struct O D_006CBA48;
extern struct O D_006CBAA0;
extern struct O D_006CBAF8;
extern struct O D_006CBB50;
extern struct O D_006CBBA8;
extern struct O D_006CBC00;
extern struct O D_006CBC58;
extern struct O D_006CBCB0;
extern struct O D_006CBD08;
extern struct E4 D_006CBD60[4];
extern struct O D_006CBD70;
extern struct O D_006CBDC8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern void handle_set(int **, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002d9328(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBC10);
            D_003FBC14 = 48.0f;
            D_003FBC18 = 84.0f;
            FUN_0018b780(&D_006CB890, 100, 100, 255, 10, 100, 100, 255, 40.0f, 30.0f, 0.0f, 0, 2, 1, 6, 0);
            FUN_0018b780(&D_006CB8E8, 100, 100, 255, 100, 100, 100, 255, 40.0f, 30.0f, 0.0f, 0, 1, 2, 6, 0);
            FUN_0018b780(&D_006CB940, 100, 100, 100, 100, 100, 100, 100, 40.0f, 30.0f, 0.0f, 0, 1, 2, 6, 0);
            FUN_0018b780(&D_006CB998, 100, 100, 255, 35, 100, 100, 255, 40.0f, 30.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB9F0, 80, 70, 100, 60, 60, 90, 120, 100.0f, 80.0f, 0.0f, 10, 1, 1, 6, 0);
            FUN_0018b780(&D_006CBA48, 100, 100, 255, 85, 100, 100, 255, 70.0f, 20.0f, 0.0f, -5, 1, 1, 9, 0);
            FUN_0018b780(&D_006CBAA0, 100, 100, 255, 16, 100, 100, 255, 30.0f, 30.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CBAF8, 239, 239, 255, 0, 0, 77, 255, 25.0f, 0.0f, 0.0f, 219, 0, 2, 8, 0);
            FUN_0018b780(&D_006CBB50, 80, 70, 255, 150, 60, 90, 120, 70.0f, 30.0f, 2.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CBBA8, 80, 70, 255, 100, 60, 90, 120, 100.0f, 100.0f, 0.0f, 15, 1, 1, 6, 0);
            FUN_0018b780(&D_006CBC00, 255, 140, 30, 130, 255, 255, 255, 5.94f, 8.57f, -9.0f, 255, 1, 2, 0, 0);
            FUN_0018b780(&D_006CBC58, 75, 75, 255, 32, 75, 150, 255, 0.0f, 100.0f, 0.0f, 72, 0, 1, 6, 0);
            FUN_0018b780(&D_006CBCB0, 75, 75, 255, 24, 75, 150, 255, 50.0f, 50.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CBD08, 80, 90, 180, 75, 150, 150, 255, 80.0f, 4.0f, 10.0f, -32, 1, 1, 5, 0);
            {
                struct E4 *p = D_006CBD60;
                int i;

                for (i = 3; i != -1; i--) {
                    p->w0 = 0; handle_set((int **)p, 0);
                    p++;
                }
            }
            FUN_0018b780(&D_006CBD70, 100, 100, 255, 75, 100, 100, 255, 30.0f, 20.0f, -2.5f, 0, 2, 1, 9, 0);
            FUN_0018b780(&D_006CBDC8, 100, 100, 255, 255, 100, 100, 255, 10.0f, 10.0f, 0.0f, 0, 0, 1, 9, 0);
        } else {
            if (D_006CBD60) {
                struct E4 *p = D_006CBD60 + 4;

                while (p != D_006CBD60) {
                    p--;
                    list_free_all((int **)p);
                }
            }
            FUN_0017c738(&D_003FBC10, 2);
        }
    }
}
