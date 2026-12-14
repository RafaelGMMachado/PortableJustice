/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB2F0, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB2F0;
extern struct O D_006C43E8;
extern struct O D_006C4440;
extern struct O D_006C4498;
extern struct O D_006C44F0;
extern struct O D_006C4548;
extern struct O D_006C45A0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_001f8cb0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB2F0);
            FUN_0018b780(&D_006C43E8, 250, 200, 200, 255, 200, 150, 150, 15.0f, 5.0f, 0.5f, 0, 1, 1, 0, 0);
            FUN_0018b780(&D_006C4440, 0, 255, 0, 64, 0, 255, 0, 4.0f, 6.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C4498, 300, 200, 48, 88, 0, 0, 0, 26.0f, 11.0f, 2.3f, 0, 1, 1, 0, 0);
            FUN_0018b780(&D_006C44F0, 100, 44, 0, 23, -77, -54, 0, 26.0f, 30.0f, 0.0f, 0, 1, 0, 5, 0);
            FUN_0018b780(&D_006C4548, 200, 150, 287, 128, 122, 106, 349, 5.94f, 8.57f, 0.0f, 0, 0, 2, 0, 0);
            FUN_0018b780(&D_006C45A0, 111, 112, 154, 80, 33, 30, 28, 8.0f, 75.0f, 0.1f, 0, 2, 0, 6, 0);
        } else {
            FUN_0017c738(&D_003FB2F0, 2);
        }
    }
}
