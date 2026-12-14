/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FB400, 4");
asm(".extern D_003FB404, 4");
asm(".extern D_003FB408, 4");
asm(".extern D_003FB40C, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FB400;
extern struct O D_006C5C48;
extern struct O D_006C5CA0;
extern struct O D_006C5CF8;
extern struct O D_006C5D50;
extern struct O D_006C5DA8;
extern struct O D_006C5E00;
extern struct O D_006C5E58;
extern int D_003FB404;
extern int D_003FB408;
extern int D_003FB40C;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002248f8(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB400);
            FUN_0018b780(&D_006C5C48, 180, 180, 140, 75, 145, 145, 36, 40.0f, 0.0f, 0.0f, 12, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5CA0, 180, 180, 140, 16, 145, 145, 36, 85.0f, 0.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5CF8, 180, 10, 320, 320, 145, 145, 36, 20.0f, 0.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5D50, 195, 195, 145, 88, 195, 195, 145, 40.0f, 40.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5DA8, 120, 120, 50, 96, 120, 120, 50, 8.0f, 4.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006C5E00, 180, 180, 140, 75, 145, 145, 36, 80.0f, 4.0f, 0.0f, 12, 1, 1, 8, 0);
            FUN_0018b780(&D_006C5E58, 180, 180, 140, 75, 145, 145, 36, 30.0f, 4.0f, 0.0f, 12, 1, 1, 8, 0);
            D_003FB404 = 140;
            D_003FB408 = 45;
            D_003FB40C = 10;
        } else {
            FUN_0017c738(&D_003FB400, 2);
        }
    }
}
