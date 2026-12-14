/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB468, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB468;
extern struct O D_006C60C0;
extern struct O D_006C6118;
extern struct O D_006C6170;
extern struct O D_006C61C8;
extern struct O D_006C6220;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0022cc00(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB468);
            FUN_0018b780(&D_006C60C0, 35, 37, 20, 10, 129, 83, 55, 55.0f, 40.0f, 10.0f, 9, 0, 1, 6, 0);
            FUN_0018b780(&D_006C6118, 35, 37, 20, 60, 95, 63, 35, 55.0f, 40.0f, 10.0f, 9, 0, 0, 6, 0);
            FUN_0018b780(&D_006C6170, 35, 37, 20, 20, 95, 63, 35, 45.0f, 35.0f, 2.0f, 3, 1, 0, 6, 0);
            FUN_0018b780(&D_006C61C8, 0, 0, 0, 20, 0, 0, 0, 20.0f, 2.0f, 0.0f, 40, 0, 0, 6, 0);
            FUN_0018b780(&D_006C6220, 35, 25, 15, 75, 35, 25, 15, 30.0f, 2.0f, 10.0f, 0, 0, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB468, 2);
        }
    }
}
