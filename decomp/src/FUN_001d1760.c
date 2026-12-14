/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB1D0, 4");
asm(".extern D_003FB1D4, 4");
asm(".extern D_003FB1D8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB1D0;
extern float D_003FB1D4;
extern float D_003FB1D8;
extern struct O D_006C30A0;
extern struct O D_006C30F8;
extern struct O D_006C3150;
extern struct O D_006C31A8;
extern struct O D_006C3200;
extern struct O D_006C3258;
extern struct O D_006C32B0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_001d1760(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB1D0);
            D_003FB1D4 = 48.0f;
            D_003FB1D8 = 84.0f;
            FUN_0018b780(&D_006C30A0, 200, 192, 64, 50, 64, 32, 0, 30.68f, 16.55f, 1.5f, 0, 2, 1, 2, 0);
            FUN_0018b780(&D_006C30F8, 200, 196, 64, 34, 200, 192, 32, 30.68f, 16.55f, 1.5f, 0, 2, 0, 2, 0);
            FUN_0018b780(&D_006C3150, 200, 192, 64, 50, 64, 32, 0, 30.68f, 16.55f, 1.5f, 0, 2, 1, 2, 0);
            FUN_0018b780(&D_006C31A8, 92, 90, 64, 34, 99, 89, 69, 30.68f, 16.55f, 1.5f, 0, 2, 0, 2, 0);
            FUN_0018b780(&D_006C3200, 128, 255, 128, 34, 128, 255, 128, 30.68f, 16.55f, 1.5f, 0, 2, 0, 2, 0);
            FUN_0018b780(&D_006C3258, 0, 255, 0, 34, 0, 192, 0, 30.68f, 16.55f, 1.5f, 0, 2, 0, 2, 0);
            FUN_0018b780(&D_006C32B0, 92, 90, 64, 34, 99, 89, 69, 30.68f, 16.55f, 1.5f, 0, 3, 0, 2, 0);
        } else {
            FUN_0017c738(&D_003FB1D0, 2);
        }
    }
}
