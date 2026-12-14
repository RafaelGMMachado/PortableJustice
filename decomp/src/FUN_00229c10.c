/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB440, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB440;
extern struct O D_006C6068;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00229c10(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB440);
            FUN_0018b780(&D_006C6068, 5, 5, 5, 85, 5, 5, 5, 30.0f, 30.0f, 0.0f, 5, 3, 0, 5, 0);
        } else {
            FUN_0017c738(&D_003FB440, 2);
        }
    }
}
