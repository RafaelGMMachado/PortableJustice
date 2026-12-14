/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB550, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB550;
extern struct O D_006C6CC8;
extern struct O D_006C6D20;
extern struct O D_006C6D78;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0024c038(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB550);
            FUN_0018b780(&D_006C6CC8, 129, 180, 180, 5, 129, 200, 200, 52.0f, 35.0f, 0.1f, 0, 2, 0, 1, 0);
            FUN_0018b780(&D_006C6D20, 129, 180, 180, 5, 129, 200, 200, 52.0f, 35.0f, 0.1f, 0, 2, 1, 1, 0);
            FUN_0018b780(&D_006C6D78, 205, 235, 255, 255, 220, 220, 255, 2.5f, 3.0f, -1.5f, 32, 1, 0, 9, 0);
        } else {
            FUN_0017c738(&D_003FB550, 2);
        }
    }
}
