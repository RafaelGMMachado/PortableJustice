/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBCB8, 4");
asm(".extern D_003FBCBC, 4");
asm(".extern D_003FBCC0, 4");
asm(".extern D_003FBCC4, 4");
asm(".extern D_003FBCD0, 4");
asm(".extern D_003FBCD4, 4");
asm(".extern D_003FBCD8, 4");
asm(".extern D_003FBCDC, 4");
asm(".extern D_003FBCC8, 4");
asm(".extern D_003FBCCC, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };
struct E12 { int w0; int w1; int w2; };

extern int D_003FBCB8;
extern float D_003FBCBC;
extern float D_003FBCC0;
extern float D_003FBCC4;
extern float D_003FBCD0;
extern float D_003FBCD4;
extern int D_003FBCD8;
extern int D_003FBCDC;
extern float D_003FBCC8;
extern float D_003FBCCC;
extern struct E12 D_006CC2C8[4];
extern struct O D_006CC2F8;
extern struct O D_006CC350;
extern struct O D_006CC3A8;
extern struct O D_006CC400;
extern struct O D_006CC458;
extern struct O D_006CC4B0;
extern struct O D_006CC508;
extern struct O D_006CC560;
extern struct O D_006CC5B8;
extern struct O D_006CC610;
extern struct O D_006CC668;
extern struct O D_006CC6C0;
extern struct O D_006CC718;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_002ea610(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBCB8);
            D_003FBCBC = 48.0f;
            D_003FBCC0 = 84.0f;
            D_003FBCC4 = 120.0f;
            D_003FBCC8 = 240.0f;
            D_003FBCCC = 1200.0f;
            D_003FBCD0 = 1200.0f;
            D_003FBCD4 = 240.0f;
            D_003FBCD8 = 60;
            D_003FBCDC = 200;
            {
                struct E12 *p = D_006CC2C8;
                int i;

                for (i = 3; i != -1; i--) {
                    p->w0 = 0; p->w1 = 0; p->w2 = 0;
                    p++;
                }
            }
            FUN_0018b780(&D_006CC2F8, 0, 200, 0, 50, 0, 255, 70, 70.0f, 44.0f, 0.0f, 120, 0, 1, 9, 0);
            FUN_0018b780(&D_006CC350, 66, 174, 48, 152, 33, 95, 135, 12.0f, 15.0f, 21.0f, 27, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC3A8, 200, 109, 48, 120, 200, 109, 48, 30.0f, 30.0f, 21.0f, 120, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC400, 200, 109, 48, 120, 33, 95, 135, 30.0f, 30.0f, 2.28f, 27, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC458, 66, 174, 48, 152, 33, 95, 135, 50.0f, 20.0f, 21.0f, 27, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC4B0, 47, 183, 25, 13, 67, 126, 64, 15.471f, 15.676f, 0.0f, 17, 3, 1, 6, 0);
            FUN_0018b780(&D_006CC508, 196, 152, 25, 108, 70, 15, 224, 30.0f, 30.0f, 0.0f, 20, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC560, 255, 38, 91, 176, 67, 0, 64, 30.0f, 30.0f, 0.0f, 92, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC5B8, 255, 38, 91, 176, 67, 0, 64, 30.0f, 30.0f, 0.0f, 92, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC610, 71, 30, 0, 63, 0, 0, 0, 31.0f, 100.0f, 0.0f, 14, 0, 0, 6, 0);
            FUN_0018b780(&D_006CC668, 0, 100, 255, 150, 70, 69, 35, 30.0f, 80.0f, 0.0f, 0, 0, 1, 6, 0);
            FUN_0018b780(&D_006CC6C0, 66, 36, 91, 185, 67, 0, 64, 5.0f, 5.0f, 0.0f, 0, 1, 1, 6, 0);
            FUN_0018b780(&D_006CC718, 0, 182, 272, 169, 47, 0, 64, 10.0f, 4.0f, 0.0f, 255, 0, 2, 6, 0);
        } else {
            FUN_0017c738(&D_003FBCB8, 2);
        }
    }
}
