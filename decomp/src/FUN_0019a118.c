#include "../include/function_names.h"
asm(".extern D_003FAD52, 2");
asm(".extern D_003FB018, 4");

extern signed char D_003FAFE3;
extern int D_003FB018;
extern short D_003FAD52;
extern char D_003D2400[];
extern void FUN_0019b7f0(int);
extern unsigned int card_command(int, int, int);
extern void task_SilentSave(void);
extern void task_add(void *, int, void *, int);
void FUN_0019a118(void)
{
  int new_var;
  D_003FAFE3 = -1;
  D_003FB018 = 0;
  FUN_0019b7f0(0);
  D_003FAD52 = 0x78;
  card_command(0x16, 0, 0);
  new_var = 0x37;
  task_add(task_SilentSave, new_var, D_003D2400, 2);
}
