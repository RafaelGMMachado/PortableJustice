/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB3C0, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB3C0;
extern struct O D_006C56F0;
extern struct O D_006C5748;
extern struct O D_006C57A0;
extern struct O D_006C57F8;
extern struct O D_006C5850;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0021c278(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB3C0);
            FUN_0018b780(&D_006C56F0, 133, 56, 38, 60, 74, 57, 452, 60.0f, 75.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006C5748, 133, 56, 38, 60, 74, 57, 452, 70.0f, 20.0f, 0.0f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_006C57A0, 133, 56, 38, 60, 74, 57, 452, 30.0f, 104.0f, 0.0f, 0, 0, 2, 8, 0);
            FUN_0018b780(&D_006C57F8, 133, 56, 38, 60, 74, 57, 452, 15.0f, 61.0f, 0.0f, 0, 3, 1, 1, 0);
            FUN_0018b780(&D_006C5850, 133, 56, 38, 60, 74, 57, 452, 5.0f, 60.0f, 0.0f, 0, 0, 1, 9, 0);
        } else {
            FUN_0017c738(&D_003FB3C0, 2);
        }
    }
}
