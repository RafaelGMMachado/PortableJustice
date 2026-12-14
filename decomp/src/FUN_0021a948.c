/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB3B0, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB3B0;
extern struct O D_006C5538;
extern struct O D_006C5590;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0021a948(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB3B0);
            FUN_0018b780(&D_006C5538, 255, 250, 10, 255, 200, 200, 0, 7.5f, 1.5f, -5.0f, 0, 1, 2, 6, 0);
            FUN_0018b780(&D_006C5590, 255, 250, 10, 32, 200, 200, 0, 7.5f, 1.5f, -11.0f, 0, 2, 1, 9, 0);
        } else {
            FUN_0017c738(&D_003FB3B0, 2);
        }
    }
}
