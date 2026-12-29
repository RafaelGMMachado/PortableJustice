/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBB28, 4");
asm(".extern D_003FBB2C, 4");
asm(".extern D_003FBB30, 4");
asm(".extern D_003FBB40, 4");
asm(".extern D_003FBB38, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };
struct E4 { int w0; };

extern int D_003FBB28;
extern float D_003FBB2C;
extern float D_003FBB30;
extern struct O D_006CA7A8;
extern int *D_003FBB38;
extern struct O D_006CA800;
extern struct O D_006CA858;
extern struct O D_006CA8B0;
extern struct O D_006CA908;
extern struct O D_006CA960;
extern struct E4 D_003FBB40[2];
extern struct O D_006CA9B8;
extern struct O D_006CAA10;
extern struct O D_006CAA68;
extern struct O D_006CAAC0;
extern struct O D_006CAB18;
extern struct O D_006CAB70;
extern struct O D_006CABC8;
extern struct O D_006CAC20;
extern struct O D_006CAC78;
extern struct O D_006CACD0;
extern struct O D_006CAD28;
extern struct O D_006CAD80;
extern struct O D_006CADD8;
extern struct O D_006CAE30;
extern struct O D_006CAE88;
extern struct O D_006CAEE0;
extern struct O D_006CAF38;
extern struct O D_006CAF90;
extern struct O D_006CAFE8;
extern struct O D_006CB040;
extern struct O D_006CB098;
extern struct O D_006CB0F0;
extern struct O D_006CB148;
extern struct O D_006CB1A0;
extern struct O D_006CB1F8;
extern struct O D_006CB250;
extern struct O D_006CB2A8;
extern struct O D_006CB300;
extern struct O D_006CB358;
extern struct O D_006CB3B0;
extern struct O D_006CB408;
extern struct O D_006CB460;
extern struct O D_006CB4B8;
extern struct O D_006CB510;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern void handle_set(int **, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002b55a0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBB28);
            D_003FBB2C = 48.0f;
            D_003FBB30 = 84.0f;
            FUN_0018b780(&D_006CA7A8, 248, 106, 16, 200, 185, 115, 135, 0.0f, 20.0f, 0.0f, 0, 1, 1, 8, 0);
            D_003FBB38 = 0;
            FUN_0018b780(&D_006CA800, 200, 100, 200, 0, 200, 100, 200, 0.0f, 3.0f, 0.0f, 255, 1, 1, 8, 0);
            FUN_0018b780(&D_006CA858, 200, 100, 200, 255, 200, 100, 200, 3.0f, 0.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CA8B0, 248, 106, 16, 30, 185, 115, 135, 40.0f, 0.0f, 0.0f, 30, 1, 1, 9, 0);
            FUN_0018b780(&D_006CA908, 251, 121, 28, 35, 251, 72, 92, 60.0f, 90.0f, 0.0f, 10, 1, 1, 9, 0);
            FUN_0018b780(&D_006CA960, 100, 0, 90, 72, 100, 0, 90, 20.0f, 20.0f, 0.0f, 0, 1, 2, 9, 0);
            {
                struct E4 *p = D_003FBB40;
                int i;

                for (i = 1; i != -1; i--) {
                    p->w0 = 0; handle_set((int **)p, 0);
                    p++;
                }
            }
            FUN_0018b780(&D_006CA9B8, 100, 150, 255, 20, 100, 150, 255, 25.0f, 25.0f, 0.0f, 15, 2, 1, 6, 0);
            FUN_0018b780(&D_006CAA10, 150, 50, 200, 90, 0, 100, 200, 20.0f, 10.0f, 0.0f, 0, 2, 1, 9, 0);
            FUN_0018b780(&D_006CAA68, 200, 100, 200, 0, 200, 100, 200, 0.0f, 3.0f, 0.0f, 255, 1, 1, 8, 0);
            FUN_0018b780(&D_006CAAC0, 75, 110, 255, 24, 75, 110, 255, 50.0f, 0.0f, 0.0f, 12, 1, 1, 8, 0);
            FUN_0018b780(&D_006CAB18, 75, 110, 255, 60, 75, 110, 255, 50.0f, 0.0f, 0.0f, 12, 1, 1, 8, 0);
            FUN_0018b780(&D_006CAB70, 100, 125, 255, 60, 100, 125, 255, 0.0f, 50.0f, -0.75f, 0, 2, 1, 6, 0);
            FUN_0018b780(&D_006CABC8, 255, 255, 255, 100, 255, 255, 255, 2.0f, 2.0f, 0.0f, 20, 0, 1, 9, 0);
            FUN_0018b780(&D_006CAC20, 100, 100, 200, 10, 65, 65, 65, 10.0f, 0.0f, 0.0f, 0, 0, 1, 0, 0);
            FUN_0018b780(&D_006CAC78, 100, 100, 200, 10, 65, 65, 65, 10.0f, 0.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CACD0, 96, 60, 96, 10, 65, 65, 65, 10.0f, 0.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CAD28, 65, 50, 0, 10, 65, 65, 65, 10.0f, 0.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CAD80, 100, 100, 200, 0, 100, 100, 200, 7.0f, 2.0f, 0.0f, 180, 1, 1, 8, 0);
            FUN_0018b780(&D_006CADD8, 50, 100, 200, 20, 200, 200, 255, 40.0f, 30.0f, 6.0f, 0, 2, 1, 0, 0);
            FUN_0018b780(&D_006CAE30, 50, 100, 200, 20, 200, 200, 255, 40.0f, 30.0f, -6.0f, 0, 2, 1, 0, 0);
            FUN_0018b780(&D_006CAE88, 125, 90, 40, 40, 100, 25, 100, 25.0f, 15.0f, 1.5f, 0, 3, 1, 6, 0);
            FUN_0018b780(&D_006CAEE0, 200, 75, 50, 50, 200, 75, 50, 30.0f, 50.0f, 0.0f, 50, 0, 1, 6, 0);
            FUN_0018b780(&D_006CAF38, 200, 75, 50, 35, 200, 75, 50, 50.0f, 100.0f, 0.0f, 50, 2, 1, 6, 0);
            FUN_0018b780(&D_006CAF90, 200, 75, 50, 65, 200, 75, 50, 75.0f, 30.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CAFE8, 200, 75, 50, 40, 200, 75, 50, 15.0f, 15.0f, 0.0f, 0, 0, 1, 6, 0);
            FUN_0018b780(&D_006CB040, 128, 0, 200, 20, 128, 0, 200, 60.0f, 60.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CB098, 200, 50, 0, 100, -64, 100, 200, 20.0f, 0.0f, 0.0f, 0, 2, 1, 6, 0);
            FUN_0018b780(&D_006CB0F0, 100, 100, 200, 30, 255, 255, 255, 40.0f, 30.0f, 3.0f, 0, 2, 1, 0, 0);
            FUN_0018b780(&D_006CB148, 0, 100, 40, 200, 75, 25, 200, 25.0f, 15.0f, 5.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB1A0, 255, 25, 25, 100, 255, 100, 100, 100.0f, 100.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006CB1F8, 164, 128, 128, 12, 64, 64, 64, 40.0f, 0.0f, 0.0f, 0, 1, 0, 6, 0);
            FUN_0018b780(&D_006CB250, 295, 195, 111, 149, 226, 11, 14, 4.0f, 6.0f, -3.3f, 24, 2, 1, 0, 0);
            FUN_0018b780(&D_006CB2A8, 75, 75, 90, 40, 50, 50, 60, 16.0f, 50.0f, 0.0f, 8, 1, 1, 4, 0);
            FUN_0018b780(&D_006CB300, 0, 255, 0, 128, 0, 255, 0, 15.0f, 15.0f, 0.0f, 0, 0, 1, 0, 0);
            FUN_0018b780(&D_006CB358, 0, 255, 0, 128, 0, 255, 0, 5.0f, 5.0f, 0.0f, 0, 0, 1, 0, 0);
            FUN_0018b780(&D_006CB3B0, 255, 0, 0, 200, -50, -50, -50, 20.0f, 70.0f, 0.0f, 0, 1, 0, 6, 0);
            FUN_0018b780(&D_006CB408, 255, 255, 0, 100, 0, -50, -50, 15.0f, 50.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB460, 128, 128, 128, 50, 128, 128, 128, 2.0f, 2.0f, 0.0f, 20, 1, 1, 9, 0);
            FUN_0018b780(&D_006CB4B8, 200, 10, 128, 128, 128, 128, 128, 12.0f, 12.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB510, 20, 40, 10, 30, 20, 40, 10, 10.0f, 50.0f, 1.0f, 0, 3, 0, 2, 0);
        } else {
            if (D_003FBB40) {
                struct E4 *p = D_003FBB40 + 2;

                while (p != D_003FBB40) {
                    p--;
                    list_free_all((int **)p);
                }
            }
            list_free_all(&D_003FBB38);
            FUN_0017c738(&D_003FBB28, 2);
        }
    }
}
