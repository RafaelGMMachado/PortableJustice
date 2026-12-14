/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB4D0, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB4D0;
extern struct O D_006C64E0;
extern struct O D_006C6538;
extern struct O D_006C6590;
extern struct O D_006C65E8;
extern struct O D_006C6640;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0023aeb0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB4D0);
            FUN_0018b780(&D_006C64E0, 0, 128, 255, 65, 0, 0, 64, 3.0f, 10.0f, -1.0f, 0, 1, 1, 2, 0);
            FUN_0018b780(&D_006C6538, 128, 128, 128, 65, 0, 0, 64, 3.0f, 10.0f, 1.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006C6590, 0, 128, 255, 5, 0, 0, 64, 30.0f, 40.0f, -1.0f, 0, 1, 0, 2, 0);
            FUN_0018b780(&D_006C65E8, 0, 128, 255, 5, 0, 0, 64, 30.0f, 40.0f, -1.0f, 0, 2, 1, 2, 0);
            FUN_0018b780(&D_006C6640, 0, 128, 255, 10, 0, 0, 64, 60.0f, 30.0f, 0.0f, 0, 1, 1, 2, 0);
        } else {
            FUN_0017c738(&D_003FB4D0, 2);
        }
    }
}
