/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBA80, 4");
asm(".extern D_003FBA84, 4");
asm(".extern D_003FBA88, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBA80;
extern float D_003FBA84;
extern float D_003FBA88;
extern struct O D_006CA6A8;
extern struct O D_006CA700;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002a01e0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBA80);
            D_003FBA84 = 48.0f;
            D_003FBA88 = 84.0f;
            FUN_0018b780(&D_006CA6A8, 100, 44, 0, 23, -77, -54, 0, 26.0f, 30.0f, 0.0f, 0, 2, 0, 5, 0);
            FUN_0018b780(&D_006CA700, 238, 210, 100, 180, 105, 63, 4, 30.0f, 5.0f, 0.95f, 0, 2, 1, 0, 0);
        } else {
            FUN_0017c738(&D_003FBA80, 2);
        }
    }
}
