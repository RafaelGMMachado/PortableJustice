#include "../include/function_names.h"
#include "../include/common.h"

struct Ent__FUN_001a5210
{
  char pad0[4];
  char f4;
  char pad5[0x23];
  char f28[0x10];
  u16 f38;
  char pad3a[0x16];
};
extern struct Ent__FUN_001a5210 D_00696A10[];
extern char D_003D37B0[];
void debug_print(s32, void *);
void stream_stop(s32);
void FUN_001a4038(s32);
void list_free_all(void *);
void sound_clear_game(void)
{
  s32 i;
  debug_print(8, D_003D37B0);
  stream_stop(0);
  stream_stop(1);
  stream_stop(2);
  i = 0;
  do
  {
    if ((D_00696A10 + i)->f4)
      FUN_001a4038(i | ((D_00696A10 + i)->f38 << 8) | 0x8000);
    list_free_all((char *)D_00696A10->f28 + i * 0x50);
    i++;
  } while (i < 0x20);
  i = 0;
  do
  {
    FUN_001a4038(i);
    i++;
  } while (i < 0x2b);
}
