/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBA90, 4");
asm(".extern D_003FBA94, 4");
asm(".extern D_003FBA98, 4");
asm(".extern D_003FBAA0, 4");
asm(".extern D_003FBAA8, 4");
asm(".extern D_003FBAB0, 4");
asm(".extern D_003FBAB8, 4");
asm(".extern D_003FBAC0, 4");
asm(".extern D_003FBAC8, 4");
asm(".extern D_003FBAD0, 4");
asm(".extern D_003FBAD8, 4");
asm(".extern D_003FBAE0, 4");
asm(".extern D_003FBAE8, 4");
asm(".extern D_003FBAF0, 4");
asm(".extern D_003FBAF8, 4");
asm(".extern D_003FBB00, 4");
asm(".extern D_003FBB08, 4");
asm(".extern D_003FBB10, 4");
asm(".extern D_003FBB18, 4");

struct P { int a; int b; };
struct E4 { int w0; };

extern int D_003FBA90;
extern float D_003FBA94;
extern float D_003FBA98;
extern struct E4 D_006CA758[15];
extern struct P D_003FBAA0;
extern const char D_003E5348[];
extern void FUN_002a16d8();
extern struct P D_003FBAA8;
extern const char D_003E5360[];
extern void FUN_002a1710();
extern struct P D_003FBAB0;
extern const char D_003E5370[];
extern void FUN_002a1738();
extern struct P D_003FBAB8;
extern const char D_003E5380[];
extern void FUN_002a1760();
extern struct P D_003FBAC0;
extern const char D_003E5398[];
extern void FUN_002a1780();
extern struct P D_003FBAC8;
extern const char D_003E53B8[];
extern void FUN_002a17a0();
extern struct P D_003FBAD0;
extern const char D_003E53D0[];
extern void FUN_002a17c0();
extern struct P D_003FBAD8;
extern const char D_003E53E8[];
extern void FUN_002a17e0();
extern struct P D_003FBAE0;
extern const char D_003E5400[];
extern void FUN_002a1808();
extern struct P D_003FBAE8;
extern const char D_003E5418[];
extern void FUN_002a1828();
extern struct P D_003FBAF0;
extern const char D_003E5430[];
extern void FUN_002a1850();
extern struct P D_003FBAF8;
extern const char D_003E5448[];
extern void FUN_002a1880();
extern struct P D_003FBB00;
extern const char D_003E5460[];
extern void FUN_002a18b8();
extern struct P D_003FBB08;
extern const char D_003E5478[];
extern void FUN_002a18d8();
extern struct P D_003FBB10;
extern const char D_003E5490[];
extern void FUN_002a1900();
extern struct P D_003FBB18;
extern const char D_003E54A8[];
extern void FUN_002a1928();

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern void FUN_0019dca8(void *, const char *, void (*)());
extern void handle_set(int **, int);

void FUN_002a1950(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBA90);
            D_003FBA94 = 48.0f;
            D_003FBA98 = 84.0f;
            {
                struct E4 *p = D_006CA758;
                int i;

                for (i = 14; i != -1; i--) {
                    p->w0 = 0; handle_set((int **)p, 0);
                    p++;
                }
            }
            FUN_0019dca8(&D_003FBAA0, D_003E5348, FUN_002a16d8);
            FUN_0019dca8(&D_003FBAA8, D_003E5360, FUN_002a1710);
            FUN_0019dca8(&D_003FBAB0, D_003E5370, FUN_002a1738);
            FUN_0019dca8(&D_003FBAB8, D_003E5380, FUN_002a1760);
            FUN_0019dca8(&D_003FBAC0, D_003E5398, FUN_002a1780);
            FUN_0019dca8(&D_003FBAC8, D_003E53B8, FUN_002a17a0);
            FUN_0019dca8(&D_003FBAD0, D_003E53D0, FUN_002a17c0);
            FUN_0019dca8(&D_003FBAD8, D_003E53E8, FUN_002a17e0);
            FUN_0019dca8(&D_003FBAE0, D_003E5400, FUN_002a1808);
            FUN_0019dca8(&D_003FBAE8, D_003E5418, FUN_002a1828);
            FUN_0019dca8(&D_003FBAF0, D_003E5430, FUN_002a1850);
            FUN_0019dca8(&D_003FBAF8, D_003E5448, FUN_002a1880);
            FUN_0019dca8(&D_003FBB00, D_003E5460, FUN_002a18b8);
            FUN_0019dca8(&D_003FBB08, D_003E5478, FUN_002a18d8);
            FUN_0019dca8(&D_003FBB10, D_003E5490, FUN_002a1900);
            FUN_0019dca8(&D_003FBB18, D_003E54A8, FUN_002a1928);
        } else {
            if (D_006CA758) {
                struct E4 *p = D_006CA758 + 15;

                while (p != D_006CA758) {
                    p--;
                    list_free_all((int **)p);
                }
            }
            FUN_0017c738(&D_003FBA90, 2);
        }
    }
}
