/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB3B8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB3B8;
extern struct O D_006C55E8;
extern struct O D_006C5640;
extern struct O D_006C5698;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0021ba10(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB3B8);
            FUN_0018b780(&D_006C55E8, 133, 56, 38, 60, 74, 57, 452, 50.0f, 120.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C5640, 133, 56, 38, 60, 74, 57, 452, 35.0f, 61.0f, 0.0f, 0, 3, 1, 1, 0);
            FUN_0018b780(&D_006C5698, 200, 100, 200, 255, 255, 255, 255, 75.0f, 75.0f, 0.0f, 0, 0, 2, 9, 0);
        } else {
            FUN_0017c738(&D_003FB3B8, 2);
        }
    }
}
