/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBCF8, 4");
asm(".extern D_003FBCFC, 4");
asm(".extern D_003FBD00, 4");
asm(".extern D_003FBD04, 4");
asm(".extern D_003FBD08, 4");
asm(".extern D_003FBD0C, 4");
asm(".extern D_003FBD10, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBCF8;
extern float D_003FBCFC;
extern float D_003FBD00;
extern float D_003FBD04;
extern float D_003FBD08;
extern float D_003FBD0C;
extern float D_003FBD10;
extern struct O D_006CC7B0;
extern struct O D_006CC808;
extern struct O D_006CC860;
extern struct O D_006CC8B8;
extern struct O D_006CC910;
extern struct O D_006CC968;
extern struct O D_006CC9C0;
extern struct O D_006CCA18;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002f2f78(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBCF8);
            D_003FBCFC = 48.0f;
            D_003FBD00 = 84.0f;
            D_003FBD04 = 42.0f;
            D_003FBD08 = 120.0f;
            D_003FBD0C = 600.0f;
            D_003FBD10 = 360.0f;
            FUN_0018b780(&D_006CC7B0, 50, 100, 200, 25, 50, 100, 200, 40.0f, 10.0f, 5.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC808, 255, 255, 255, 0, 255, 255, 255, 10.0f, 2.0f, 0.0f, 255, 0, 1, 9, 0);
            FUN_0018b780(&D_006CC860, 65, 65, 255, 40, 100, 200, 200, 40.0f, 150.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC8B8, 255, 10, 10, 30, 255, 25, 25, 60.0f, 60.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CC910, 100, 100, 150, 50, 100, 100, 150, 40.0f, 40.0f, 5.0f, 0, 1, 1, 5, 0);
            FUN_0018b780(&D_006CC968, 100, 100, 150, 50, 100, 100, 150, 20.0f, 10.0f, 25.0f, 0, 0, 1, 6, 0);
            FUN_0018b780(&D_006CC9C0, 190, 60, 20, 120, -64, -64, -64, 80.0f, 150.0f, 4.0f, 0, 2, 0, 4, 0);
            FUN_0018b780(&D_006CCA18, 190, 60, 20, 120, -64, -64, -64, 80.0f, 80.0f, 4.0f, 0, 1, 1, 4, 0);
        } else {
            FUN_0017c738(&D_003FBCF8, 2);
        }
    }
}
