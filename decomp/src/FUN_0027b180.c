/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBA58, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBA58;
extern struct O D_006C7A60;
extern struct O D_006C7AB8;
extern struct O D_006C7B10;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0027b180(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBA58);
            FUN_0018b780(&D_006C7A60, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
            FUN_0018b780(&D_006C7AB8, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
            FUN_0018b780(&D_006C7B10, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
        } else {
            FUN_0017c738(&D_003FBA58, 2);
        }
    }
}
