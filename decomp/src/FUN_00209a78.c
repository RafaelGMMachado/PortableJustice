/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB340, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB340;
extern struct O D_006C5048;
extern struct O D_006C50A0;
extern struct O D_006C50F8;
extern struct O D_006C5150;
extern struct O D_006C51A8;
extern struct O D_006C5200;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00209a78(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB340);
            FUN_0018b780(&D_006C5048, 29, 28, 26, 28, 34, 30, 26, 73.0f, 83.0f, 0.36f, 0, 3, 1, 2, 0);
            FUN_0018b780(&D_006C50A0, 16, 16, 16, 16, 0, 0, 0, 73.0f, 83.0f, 0.36f, 0, 3, 1, 2, 0);
            FUN_0018b780(&D_006C50F8, 151, 183, 189, 64, 128, 128, 128, 52.0f, 56.0f, 1.03f, 0, 2, 3, 0, 0);
            FUN_0018b780(&D_006C5150, 240, 240, 240, 200, 160, 160, 160, 3.5f, 5.9f, -5.5f, 170, 2, 2, 2, 0);
            FUN_0018b780(&D_006C51A8, 128, 128, 248, 128, 16, 16, 32, 58.0f, 37.0f, 0.0f, 32, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5200, 64, 64, 112, 257, 16, 16, 64, 66.0f, 140.0f, 0.0f, 0, 1, 1, 2, 0);
        } else {
            FUN_0017c738(&D_003FB340, 2);
        }
    }
}
