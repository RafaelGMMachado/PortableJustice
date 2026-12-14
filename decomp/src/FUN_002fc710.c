/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBD68, 4");
asm(".extern D_003FBD6C, 4");
asm(".extern D_003FBD70, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBD68;
extern float D_003FBD6C;
extern float D_003FBD70;
extern struct O D_006CCB70;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002fc710(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBD68);
            D_003FBD6C = 48.0f;
            D_003FBD70 = 84.0f;
            FUN_0018b780(&D_006CCB70, 149, 320, 0, 13, -64, 0, 320, 50.0f, 50.0f, 0.0f, 40, 0, 1, 9, 0);
        } else {
            FUN_0017c738(&D_003FBD68, 2);
        }
    }
}
