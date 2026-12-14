/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBC80, 4");
asm(".extern D_003FBC84, 4");
asm(".extern D_003FBC88, 4");
asm(".extern D_003FBC8C, 4");
asm(".extern D_003FBC90, 4");
asm(".extern D_003FBC94, 4");
asm(".extern D_003FBC98, 4");
asm(".extern D_003FBC9C, 4");
asm(".extern D_003FBCA0, 4");
asm(".extern D_003FBCA4, 4");
asm(".extern D_003FBCA8, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBC80;
extern float D_003FBC84;
extern float D_003FBC88;
extern float D_003FBC8C;
extern float D_003FBC90;
extern float D_003FBC94;
extern int D_003FBC98;
extern int D_003FBC9C;
extern float D_003FBCA0;
extern int D_003FBCA4;
extern float D_003FBCA8;
extern struct O D_006CC0B8;
extern struct O D_006CC110;
extern struct O D_006CC168;
extern struct O D_006CC1C0;
extern struct O D_006CC218;
extern struct O D_006CC270;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002e5b48(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBC80);
            D_003FBC84 = 48.0f;
            D_003FBC88 = 84.0f;
            D_003FBC8C = 72.0f;
            D_003FBC90 = 6000.0f;
            D_003FBC94 = 240.0f;
            D_003FBC98 = 60;
            D_003FBC9C = 125;
            D_003FBCA0 = 168.0f;
            D_003FBCA4 = 136;
            D_003FBCA8 = 120.0f;
            FUN_0018b780(&D_006CC0B8, 200, 200, 200, 50, 200, 200, 200, 20.0f, 100.0f, 0.0f, 0, 0, 1, 6, 0);
            FUN_0018b780(&D_006CC110, 160, 70, 0, 80, 160, 70, 0, 35.0f, 23.0f, 0.0f, 30, 0, 1, 4, 0);
            FUN_0018b780(&D_006CC168, 220, 72, 64, 100, 220, 72, 64, 20.0f, 0.0f, 0.0f, 0, 1, 1, 4, 0);
            FUN_0018b780(&D_006CC1C0, 100, 100, 72, 16, 60, 60, 50, 60.0f, 50.0f, 2.0f, 0, 1, 0, 2, 0);
            FUN_0018b780(&D_006CC218, 100, 100, 72, 32, 60, 60, 50, 60.0f, 50.0f, 2.0f, 0, 2, 0, 2, 0);
            FUN_0018b780(&D_006CC270, 26, 26, 26, 200, 0, 0, 0, 60.0f, 30.0f, 1.5f, 0, 3, 0, 3, 0);
        } else {
            FUN_0017c738(&D_003FBC80, 2);
        }
    }
}
