/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB560, 4");
asm(".extern D_003FB564, 4");
asm(".extern D_003FB568, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB560;
extern float D_003FB564;
extern float D_003FB568;
extern struct O D_006C6F88;
extern struct O D_006C6FE0;
extern struct O D_006C7038;
extern struct O D_006C7090;
extern struct O D_006C70E8;
extern struct O D_006C7140;
extern struct O D_006C7198;
extern struct O D_006C71F0;
extern struct O D_006C7248;
extern struct O D_006C72A0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00251968(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB560);
            D_003FB564 = 48.0f;
            D_003FB568 = 84.0f;
            FUN_0018b780(&D_006C6F88, 151, 183, 189, 189, 128, 128, 128, 52.0f, 56.0f, 1.13f, 0, 1, 3, 0, 0);
            FUN_0018b780(&D_006C6FE0, 10, 10, 10, 16, 0, 0, 0, 24.0f, 36.0f, 1.76f, 0, 3, 0, 4, 0);
            FUN_0018b780(&D_006C7038, 0, 0, 0, 200, 0, 0, 0, 40.0f, 25.0f, 6.0f, 0, 1, 3, 6, 0);
            FUN_0018b780(&D_006C7090, 200, 50, 50, 100, 200, 50, 50, 15.0f, 12.0f, 0.0f, -64, 1, 1, 8, 0);
            FUN_0018b780(&D_006C70E8, 200, 50, 25, 100, -64, -64, -64, 15.0f, 12.0f, 0.0f, -64, 1, 1, 8, 0);
            FUN_0018b780(&D_006C7140, 200, 50, 50, 100, 200, 50, 50, 28.0f, 10.0f, 0.0f, -64, 0, 1, 8, 0);
            FUN_0018b780(&D_006C7198, 200, 0, 0, 90, 0, 0, 0, 40.0f, 0.0f, 0.0f, 0, 1, 0, 7, 0);
            FUN_0018b780(&D_006C71F0, 200, 100, 0, 100, 200, 100, 0, 30.0f, 0.0f, 0.0f, -48, 1, 1, 8, 0);
            FUN_0018b780(&D_006C7248, 10, 10, 10, 255, 5, 5, 5, 40.0f, 0.0f, 0.0f, 0, 1, 0, 4, 0);
            FUN_0018b780(&D_006C72A0, 255, 0, 0, 26, 200, 20, 10, 20.0f, 20.0f, 0.0f, 26, 0, 0, 6, 0);
        } else {
            FUN_0017c738(&D_003FB560, 2);
        }
    }
}
