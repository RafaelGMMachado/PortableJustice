/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBA48, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBA48;
extern struct O D_006C7A08;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0027a0a8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBA48);
            FUN_0018b780(&D_006C7A08, 50, 200, 50, 9, 50, 200, 50, 40.0f, 10.0f, 0.0f, 0, 2, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FBA48, 2);
        }
    }
}
