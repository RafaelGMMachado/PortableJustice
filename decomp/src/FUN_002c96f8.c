/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBB78, 4");
asm(".extern D_003FBB7C, 4");
asm(".extern D_003FBB80, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBB78;
extern float D_003FBB7C;
extern float D_003FBB80;
extern struct O D_006CB568;
extern struct O D_006CB5C0;
extern struct O D_006CB618;
extern struct O D_006CB670;
extern struct O D_006CB6C8;
extern struct O D_006CB720;
extern struct O D_006CB778;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002c96f8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBB78);
            D_003FBB7C = 48.0f;
            D_003FBB80 = 84.0f;
            FUN_0018b780(&D_006CB568, 25, 0, 50, 200, 200, 0, 200, 50.0f, 5.0f, 0.0f, 0, 1, 1, 4, 0);
            FUN_0018b780(&D_006CB5C0, 25, 0, 50, 80, 200, 0, 200, 50.0f, 5.0f, 0.0f, 20, 1, 0, 4, 0);
            FUN_0018b780(&D_006CB618, 200, 100, 200, 0, 200, 100, 200, 0.0f, 3.0f, 0.0f, 255, 1, 1, 8, 0);
            FUN_0018b780(&D_006CB670, 100, 200, 100, 36, 100, 100, 200, 20.0f, 20.0f, -5.0f, 0, 2, 2, 6, 0);
            FUN_0018b780(&D_006CB6C8, 100, 200, 100, 36, 100, 100, 200, 80.0f, 60.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB720, 80, 70, 255, 255, 60, 90, 120, 100.0f, 0.0f, 0.0f, 150, 1, 1, 6, 0);
            FUN_0018b780(&D_006CB778, 250, 190, 50, 15, 190, 55, 80, 20.0f, 20.0f, 0.0f, 0, 2, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FBB78, 2);
        }
    }
}
