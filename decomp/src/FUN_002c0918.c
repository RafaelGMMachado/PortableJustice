#include "../include/function_names.h"
#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)

struct Req__FUN_002c0918
{
  void *self;
  s32 a;
  void *h;
  s32 c;
  s32 d;
};
void handle_set(void *, void *);
void FUN_00258ae8(void *, void *);
void FUN_00394208(void *, s32);
void ScriptActor_v26(void *self, s32 a, void *p)
{
  struct Req__FUN_002c0918 r;
  void *x = VC(self, 38);
  VC(x, 9);
  r.self = self;
  r.a = a;
  r.h = 0;
  handle_set(&r.h, p);
  r.d = 1;
  r.c = 0;
  FUN_00258ae8(self, &r);
  FUN_00394208(&r, 2);
}
