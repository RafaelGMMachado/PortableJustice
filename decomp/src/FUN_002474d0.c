/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB540, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB540;
extern struct O D_006C6A08;
extern struct O D_006C6A60;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002474d0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB540);
            FUN_0018b780(&D_006C6A08, 50, 50, 50, 20, 50, 50, 50, 20.0f, 20.0f, 0.0f, 10, 1, 1, 6, 0);
            FUN_0018b780(&D_006C6A60, 50, 50, 50, 120, 50, 50, 50, 80.0f, 50.0f, 0.0f, 0, 1, 3, 6, 0);
        } else {
            FUN_0017c738(&D_003FB540, 2);
        }
    }
}
