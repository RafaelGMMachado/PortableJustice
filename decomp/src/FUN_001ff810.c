/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB308, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB308;
extern struct O D_006C4968;
extern struct O D_006C49C0;
extern struct O D_006C4A18;
extern struct O D_006C4A70;
extern struct O D_006C4AC8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_001ff810(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB308);
            FUN_0018b780(&D_006C4968, 250, 100, 100, 164, 250, 0, 0, 14.0f, 0.0f, 5.76f, 132, 1, 1, 4, 0);
            FUN_0018b780(&D_006C49C0, 250, 100, 100, 255, 250, 0, 0, 14.0f, 0.0f, 5.76f, 132, 1, 3, 4, 0);
            FUN_0018b780(&D_006C4A18, 250, 120, 120, 200, 250, 0, 0, 150.0f, 15.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C4A70, 230, 0, 0, 128, 60, 0, 0, 25.0f, 0.05f, -2.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C4AC8, 250, 120, 120, 64, 64, 0, 0, 40.0f, 40.0f, 0.0f, 0, 0, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB308, 2);
        }
    }
}
