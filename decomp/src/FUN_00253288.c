/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB570, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB570;
extern struct O D_006C72F8;
extern struct O D_006C7350;
extern struct O D_006C73A8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00253288(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB570);
            FUN_0018b780(&D_006C72F8, 0, 128, 255, 64, 0, 0, 64, 40.0f, 40.0f, 0.0f, 0, 0, 1, 6, 0);
            FUN_0018b780(&D_006C7350, 255, 255, 255, 24, 0, 128, 255, 30.0f, 5.0f, 0.0f, 8, 1, 2, 6, 0);
            FUN_0018b780(&D_006C73A8, 151, 183, 189, 189, 128, 128, 128, 52.0f, 56.0f, 1.03f, 0, 3, 3, 0, 0);
        } else {
            FUN_0017c738(&D_003FB570, 2);
        }
    }
}
