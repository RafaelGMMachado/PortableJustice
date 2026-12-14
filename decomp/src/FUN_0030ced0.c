/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBE48, 4");
asm(".extern D_003FBE58, 4");
asm(".extern D_003FBE4C, 4");
asm(".extern D_003FBE50, 4");
asm(".extern D_003FBE54, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBE48;
extern int D_003FBE58;
extern float D_003FBE4C;
extern float D_003FBE50;
extern int D_003FBE54;
extern struct O D_006CDE88;
extern struct O D_006CDEE0;
extern struct O D_006CDF38;
extern struct O D_006CDF90;
extern struct O D_006CDFE8;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0030ced0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBE48);
            D_003FBE4C = 48.0f;
            D_003FBE50 = 84.0f;
            D_003FBE54 = 1200;
            D_003FBE58 = 480;
            FUN_0018b780(&D_006CDE88, 233, 156, 138, 20, 74, 57, 452, 75.0f, 75.0f, 0.0f, 0, 0, 1, 9, 0);
            FUN_0018b780(&D_006CDEE0, 13, 54, 114, 36, 3, 26, 19, 6.828f, 9.706f, 0.851f, 2, 3, 1, 2, 0);
            FUN_0018b780(&D_006CDF38, 180, 10, 0, 36, 50, 26, 3, 6.828f, 9.706f, 0.851f, 2, 3, 1, 2, 0);
            FUN_0018b780(&D_006CDF90, 13, 54, 73, 60, 3, 26, 29, 4.491f, 9.618f, 3.541f, 26, 3, 1, 5, 0);
            FUN_0018b780(&D_006CDFE8, 46, 46, 103, 193, 175, 126, 241, 6.483f, 5.616f, 0.0f, 255, 0, 1, 0, 0);
        } else {
            FUN_0017c738(&D_003FBE48, 2);
        }
    }
}
