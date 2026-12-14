/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB4D8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB4D8;
extern struct O D_006C6698;
extern struct O D_006C66F0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0023c3f8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB4D8);
            FUN_0018b780(&D_006C6698, 21, 101, 255, 70, 0, 32, 217, 7.0f, 3.0f, -5.0f, 0, 1, 1, 8, 0);
            FUN_0018b780(&D_006C66F0, 77, 156, 233, 30, 25, 25, 217, 7.0f, 3.0f, -5.0f, 0, 1, 1, 8, 0);
        } else {
            FUN_0017c738(&D_003FB4D8, 2);
        }
    }
}
