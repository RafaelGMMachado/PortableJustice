/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FAAD8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FAAD8;
extern struct O D_005617F8;
extern struct O D_00561850;
extern struct O D_005618A8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0014b3f0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAAD8);
            FUN_0018b780(&D_005617F8, 300, 200, 48, 88, 244, 56, 4, 26.0f, 11.0f, 2.3f, 26, 1, 1, 0, 0);
            FUN_0018b780(&D_00561850, 136, 131, 92, 136, 391, 46, 67, 25.0f, 5.0f, 0.5f, 0, 1, 1, 9, 0);
            FUN_0018b780(&D_005618A8, 375, 267, 92, 128, 55, 55, 4, 5.0f, 8.0f, -0.37f, 0, 2, 2, 0, 0);
        } else {
            FUN_0017c738(&D_003FAAD8, 2);
        }
    }
}
