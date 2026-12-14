/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB428, 4");
asm(".extern D_003FB42C, 4");
asm(".extern D_003FB430, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB428;
extern float D_003FB42C;
extern float D_003FB430;
extern struct O D_006C6010;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002286d8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB428);
            D_003FB42C = 48.0f;
            D_003FB430 = 84.0f;
            FUN_0018b780(&D_006C6010, 5, 5, 5, 85, 5, 5, 5, 30.0f, 30.0f, 0.0f, 5, 2, 0, 5, 0);
        } else {
            FUN_0017c738(&D_003FB428, 2);
        }
    }
}
