/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB508, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB508;
extern struct O D_006C6958;
extern struct O D_006C69B0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00241390(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB508);
            FUN_0018b780(&D_006C6958, 50, 50, 50, 20, 50, 50, 50, 20.0f, 20.0f, 0.0f, 10, 1, 1, 6, 0);
            FUN_0018b780(&D_006C69B0, 50, 50, 50, 120, 50, 50, 50, 80.0f, 50.0f, 0.0f, 0, 1, 3, 6, 0);
        } else {
            FUN_0017c738(&D_003FB508, 2);
        }
    }
}
