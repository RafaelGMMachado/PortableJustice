/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBDA8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBDA8;
extern struct O D_006CCF90;
extern struct O D_006CCFE8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00303f00(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBDA8);
            FUN_0018b780(&D_006CCF90, 255, 255, 0, 128, 50, 50, 50, 10.0f, 5.0f, 0.0f, 10, 0, 1, 8, 0);
            FUN_0018b780(&D_006CCFE8, 255, 255, 255, 128, 50, 50, 50, 5.0f, 2.0f, 0.0f, 10, 0, 1, 8, 0);
        } else {
            FUN_0017c738(&D_003FBDA8, 2);
        }
    }
}
