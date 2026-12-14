/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
asm(".extern D_003FBEF8, 4");
asm(".extern D_003FBEFC, 4");
asm(".extern D_003FBF00, 4");

struct O { int pad; int a; int b; char rest[0x4C]; };

extern int D_003FBEF8;
extern float D_003FBEFC;
extern float D_003FBF00;
extern struct O D_006CE7F0;
extern struct O D_006CE848;
extern struct O D_006CE8A0;
extern struct O D_006CE8F8;
extern struct O D_006CE950;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00318700(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBEF8);
            D_003FBEFC = 48.0f;
            D_003FBF00 = 84.0f;
            FUN_0018b780(&D_006CE7F0, 255, 205, 232, 13, 128, 143, 191, 20.0f, 60.0f, -1.775f, 0, 3, 1, 6, 0);
            FUN_0018b780(&D_006CE848, 235, 205, 232, 4, 128, 143, 191, 20.0f, 60.0f, -5.933f, 0, 3, 1, 6, 0);
            FUN_0018b780(&D_006CE8A0, 255, 205, 232, 4, 128, 143, 191, 2.0f, 65.0f, 1.156f, 50, 3, 0, 8, 0);
            FUN_0018b780(&D_006CE8F8, 235, 128, 155, 40, 128, 143, 191, 65.0f, 65.0f, 0.771f, 2, 2, 1, 8, 0);
            FUN_0018b780(&D_006CE950, 235, 205, 232, 28, 128, 143, 191, 20.0f, 60.0f, 6.5f, 0, 1, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FBEF8, 2);
        }
    }
}
