/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB2F8, 4");
asm(".extern D_003FB2FC, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB2F8;
extern int D_003FB2FC;
extern struct O D_006C45F8;
extern struct O D_006C4650;
extern struct O D_006C46A8;
extern struct O D_006C4700;
extern struct O D_006C4758;
extern struct O D_006C47B0;
extern struct O D_006C4808;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_001faf28(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB2F8);
            D_003FB2FC = 278304506;
            FUN_0018b780(&D_006C45F8, 169, 169, 169, 5, 196, 196, 196, 52.0f, 35.0f, 1.2f, 5, 3, 0, 1, 0);
            FUN_0018b780(&D_006C4650, 220, 220, 240, 6, 220, 220, 250, 50.0f, 30.1f, 0.1f, 6, 3, 0, 2, 0);
            FUN_0018b780(&D_006C46A8, 205, 205, 255, 255, 220, 220, 255, 2.5f, 0.01f, -1.5f, 255, 1, 0, 9, 0);
            FUN_0018b780(&D_006C4700, 50, 50, 40, 255, 0, 0, 0, 8.0f, 0.1f, -0.4f, 255, 2, 0, 9, 0);
            FUN_0018b780(&D_006C4758, 255, 255, 255, 255, 255, 255, 255, 32.0f, 0.0f, 0.0f, 255, 1, 3, 9, 0);
            FUN_0018b780(&D_006C47B0, 255, 150, 150, 64, 200, 100, 100, 4.0f, 4.0f, 1.4f, 64, 1, 0, 9, 0);
            FUN_0018b780(&D_006C4808, 255, 150, 150, 64, 200, 100, 100, 3.0f, 3.0f, 1.4f, 64, 2, 0, 9, 0);
        } else {
            FUN_0017c738(&D_003FB2F8, 2);
        }
    }
}
