/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB470, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB470;
extern struct O D_006C6278;
extern struct O D_006C62D0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0022f378(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB470);
            FUN_0018b780(&D_006C6278, 47, 183, 25, 5, 67, 126, 64, 30.0f, 30.0f, 0.0f, 5, 0, 1, 6, 0);
            FUN_0018b780(&D_006C62D0, 47, 183, 25, 5, 67, 126, 64, 50.0f, 50.0f, 0.0f, 5, 0, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB470, 2);
        }
    }
}
