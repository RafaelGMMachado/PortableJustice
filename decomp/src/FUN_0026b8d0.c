/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB998, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB998;
extern struct O D_006C7708;
extern struct O D_006C7760;
extern struct O D_006C77B8;
extern struct O D_006C7810;
extern struct O D_006C7868;
extern struct O D_006C78C0;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0026b8d0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB998);
            FUN_0018b780(&D_006C7708, 81, 236, 0, 113, 0, 6, 125, 8.0f, 1.0f, 0.0f, 16, 1, 1, 6, 0);
            FUN_0018b780(&D_006C7760, 0, 75, 227, 127, 0, 0, 0, 8.0f, 1.0f, 0.0f, 164, 1, 1, 6, 0);
            FUN_0018b780(&D_006C77B8, 168, 17, 0, 139, 20, 0, 0, 8.0f, 1.0f, 0.0f, 14, 1, 1, 6, 0);
            FUN_0018b780(&D_006C7810, 200, 87, 0, 166, 44, 0, 0, 8.0f, 1.0f, 0.0f, 16, 1, 1, 6, 0);
            FUN_0018b780(&D_006C7868, 203, 161, 0, 101, 65, 0, 0, 8.0f, 1.0f, 0.0f, 16, 1, 1, 6, 0);
            FUN_0018b780(&D_006C78C0, 128, 0, 128, 120, 27, 0, 110, 8.0f, 1.0f, 0.0f, 24, 1, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB998, 2);
        }
    }
}
