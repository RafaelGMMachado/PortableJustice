/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB310, 4");
asm(".extern D_003FB314, 4");
asm(".extern D_003FB318, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB310;
extern float D_003FB314;
extern float D_003FB318;
extern struct O D_006C4B20;
extern struct O D_006C4B78;
extern struct O D_006C4BD0;
extern struct O D_006C4C28;
extern struct O D_006C4C80;
extern struct O D_006C4CD8;
extern struct O D_006C4D30;
extern struct O D_006C4D88;
extern struct O D_006C4DE0;
extern struct O D_006C4E38;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00202c28(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB310);
            D_003FB314 = 48.0f;
            D_003FB318 = 84.0f;
            FUN_0018b780(&D_006C4B20, 151, 183, 189, 189, 128, 128, 128, 52.0f, 56.0f, 1.13f, 0, 1, 3, 0, 0);
            FUN_0018b780(&D_006C4B78, 10, 10, 10, 16, 0, 0, 0, 24.0f, 36.0f, 1.76f, 0, 3, 0, 4, 0);
            FUN_0018b780(&D_006C4BD0, 0, 0, 0, 200, 0, 0, 0, 40.0f, 25.0f, 6.0f, 0, 1, 3, 6, 0);
            FUN_0018b780(&D_006C4C28, 200, 50, 50, 100, 200, 50, 50, 15.0f, 12.0f, 0.0f, -64, 1, 1, 8, 0);
            FUN_0018b780(&D_006C4C80, 200, 50, 25, 100, -64, -64, -64, 15.0f, 12.0f, 0.0f, -64, 1, 1, 8, 0);
            FUN_0018b780(&D_006C4CD8, 200, 50, 50, 100, 200, 50, 50, 28.0f, 10.0f, 0.0f, -64, 0, 1, 8, 0);
            FUN_0018b780(&D_006C4D30, 200, 0, 0, 90, 0, 0, 0, 40.0f, 0.0f, 0.0f, 0, 1, 0, 7, 0);
            FUN_0018b780(&D_006C4D88, 200, 100, 0, 100, 200, 100, 0, 30.0f, 0.0f, 0.0f, -48, 1, 1, 8, 0);
            FUN_0018b780(&D_006C4DE0, 10, 10, 10, 255, 5, 5, 5, 40.0f, 0.0f, 0.0f, 0, 1, 0, 4, 0);
            FUN_0018b780(&D_006C4E38, 255, 0, 0, 26, 200, 20, 10, 20.0f, 20.0f, 0.0f, 26, 0, 0, 6, 0);
        } else {
            FUN_0017c738(&D_003FB310, 2);
        }
    }
}
