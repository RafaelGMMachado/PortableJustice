/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB410, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB410;
extern struct O D_006C5EB0;
extern struct O D_006C5F08;
extern struct O D_006C5F60;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002261f8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB410);
            FUN_0018b780(&D_006C5EB0, 255, 0, 255, 100, 217, 217, 25, 10.0f, 1.0f, -10.0f, 0, 2, 1, 8, 0);
            FUN_0018b780(&D_006C5F08, 77, 188, 233, 128, 25, 25, 217, 10.0f, 1.0f, -10.0f, 0, 2, 1, 8, 0);
            FUN_0018b780(&D_006C5F60, 25, 25, 217, 128, 25, 25, 217, 30.0f, 1.0f, -10.0f, 0, 2, 1, 8, 0);
        } else {
            FUN_0017c738(&D_003FB410, 2);
        }
    }
}
