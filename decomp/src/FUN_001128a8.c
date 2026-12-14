/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FA960, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FA960;
extern struct O D_004C0148;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_001128a8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FA960);
            FUN_0018b780(&D_004C0148, 94, 106, 290, 35, 1, 267, 3, 10.0f, 0.0f, 0.0f, 282, 0, 1, 3, 0);
        } else {
            FUN_0017c738(&D_003FA960, 2);
        }
    }
}
