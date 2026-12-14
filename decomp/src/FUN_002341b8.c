/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB498, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB498;
extern struct O D_006C6430;
extern struct O D_006C6488;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002341b8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB498);
            FUN_0018b780(&D_006C6430, 50, 224, 50, 10, 0, 130, 0, 5.0f, 10.0f, -1.4f, 128, 0, 1, 12, 0);
            FUN_0018b780(&D_006C6488, 200, 250, 220, 128, 0, 150, 0, 5.0f, 0.0f, -6.4f, 32, 0, 1, 2, 0);
        } else {
            FUN_0017c738(&D_003FB498, 2);
        }
    }
}
