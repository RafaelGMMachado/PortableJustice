struct Obj__FUN_0026b4b0
{
  char pad[0xac];
  int fac;
};
void FUN_0026b4b0(struct Obj__FUN_0026b4b0 *o, int *r, int *g, int *b, int *a)
{
  int k;
  int t;
  *b = 0xff;
  *g = 0xff;
  *r = 0xff;
  k = o->fac;
  if (k == 0)
  {
    *r = 0xec;
    *g = 0x1d;
    t = 0x2c;
    goto tail;
  }
  else if (k == 1)
  {
    *r = 0xa3;
    *g = 0x3a;
    *b = 0xe;
    *a = 0x35;
    return;
  }
  else if (k == 2)
  {
    *r = 0x80;
    *g = 0;
    *b = 0xda;
    *a = 0x2c;
    return;
  }
  else if (k == 3)
  {
    *r = 0;
    *g = 0xdc;
    *b = 0x1e;
    *a = 0x2c;
    return;
  }
  else if (k == 4)
  {
    *r = 0;
    *g = 0x53;
    *b = 0xf3;
    *a = 0x36;
    return;
  }
  else if (k == 5)
  {
    *r = 0xb2;
    *g = 0x80;
    t = 0x1c;
  tail:
    *b = 0;
    *a = t;
  }
}
