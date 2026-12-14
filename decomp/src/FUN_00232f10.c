/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB490, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB490;
extern struct O D_006C6328;
extern struct O D_006C6380;
extern struct O D_006C63D8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00232f10(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB490);
            FUN_0018b780(&D_006C6328, 0, 255, 0, 200, 0, 255, 0, 40.0f, 40.0f, 0.0f, 0, 0, 0, 9, 0);
            FUN_0018b780(&D_006C6380, 0, 255, 0, 200, 0, 255, 0, 5.0f, 5.0f, 0.0f, 0, 0, 0, 9, 0);
            FUN_0018b780(&D_006C63D8, 30, 20, 10, 64, 40, 40, 40, 20.0f, 40.0f, -5.0f, 0, 2, 0, 2, 0);
        } else {
            FUN_0017c738(&D_003FB490, 2);
        }
    }
}
