#include "../include/function_names.h"
typedef struct H
{
  char p[0xC];
  char *w;
} H;
extern void list_free_all(H **p);
extern void FUN_00174bc8(H **p, char *a, char *b);
extern char D_006C7400[];
void handle_set(H **p, char *s)
{
  if (((*p) == 0) || ((*p)->w != s))
  {
    list_free_all(p);
    *p = 0;
#ifdef __mips__
    if (((s != 0) && ((((unsigned) (__SIZE_TYPE__) (s + 0xFFF00000)) <= 0x7F00000) || (((unsigned) (__SIZE_TYPE__) (s - -0x90000000)) < 0x4001))) && (s != D_006C7400))
#else  /* a faixa de endereços é a da memória do console */
    if (s != 0 && s != D_006C7400)
#endif
    {
      FUN_00174bc8(p, s + 0x20, s);
    }
  }
}
