/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB3E8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB3E8;
extern struct O D_006C58A8;
extern struct O D_006C5900;
extern struct O D_006C5958;
extern struct O D_006C59B0;
extern struct O D_006C5A08;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00221298(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB3E8);
            FUN_0018b780(&D_006C58A8, 200, 100, 15, 88, 32, 32, 128, 30.0f, 30.0f, 0.0f, 0, 2, 1, 2, 0);
            FUN_0018b780(&D_006C5900, 375, 267, 92, 128, 55, 55, 4, 5.0f, 8.0f, -0.37f, 0, 2, 2, 0, 0);
            FUN_0018b780(&D_006C5958, 155, 55, 0, 10, 16, 32, 164, 70.0f, 0.0f, 0.0f, 6, 1, 1, 4, 0);
            FUN_0018b780(&D_006C59B0, 255, 255, 255, 24, 0, 0, 0, 10.0f, 0.0f, 0.0f, 0, 1, 2, 2, 0);
            FUN_0018b780(&D_006C5A08, 200, 100, 15, 200, 72, 32, 36, 60.0f, 60.0f, 0.0f, 0, 1, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB3E8, 2);
        }
    }
}
