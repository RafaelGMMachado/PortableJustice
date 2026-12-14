/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB548, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB548;
extern struct O D_006C6AB8;
extern struct O D_006C6B10;
extern struct O D_006C6B68;
extern struct O D_006C6BC0;
extern struct O D_006C6C18;
extern struct O D_006C6C70;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00249f30(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB548);
            FUN_0018b780(&D_006C6AB8, 255, 255, 0, 20, 255, 255, 0, 40.0f, 40.0f, 0.0f, 20, 0, 1, 9, 0);
            FUN_0018b780(&D_006C6B10, 250, 250, 120, 20, 255, 255, 255, 30.0f, 10.0f, 0.0f, 0, 1, 0, 9, 0);
            FUN_0018b780(&D_006C6B68, 250, 250, 120, 200, 250, 250, 0, 20.0f, 40.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006C6BC0, 250, 250, 120, 20, 255, 255, 255, 20.0f, 10.0f, 0.0f, 0, 2, 0, 9, 0);
            FUN_0018b780(&D_006C6C18, 250, 250, 120, 20, 255, 255, 255, 104.0f, 10.0f, 0.0f, 0, 1, 2, 8, 0);
            FUN_0018b780(&D_006C6C70, 30, 20, 10, 64, 40, 40, 40, 20.0f, 40.0f, 1.0f, 0, 2, 0, 2, 0);
        } else {
            FUN_0017c738(&D_003FB548, 2);
        }
    }
}
