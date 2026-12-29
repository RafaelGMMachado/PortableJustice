#include "../include/function_names.h"
typedef struct VT {
  char pad[0x18];
  short delta;
  short idx;
  char *(*pfn)(char *, int, int);
} VT;
typedef struct Obj {
  VT *vt;
} Obj;
extern char * volatile D_003F81D0;
extern char D_003A6608[];
extern void string_manager_create(void);
char *FUN_001aea70(int a)
{
  char *r;
  char *o;
  VT *new_var;
  r = D_003F81D0;
  o = r;
  if (!o)
  {
    string_manager_create();
  }
  o = D_003F81D0;
  new_var = ((Obj *) o)->vt;
  {
    VT *t = new_var;
    int delta = t->delta;
    r = t->pfn(o + delta, a, 0);
  }
  if (!r)
  {
    r = D_003A6608;
  }
  return r;
}
