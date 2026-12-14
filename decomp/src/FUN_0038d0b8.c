typedef struct E
{
  int a;
  int b;
  char p[0x14];
  short c;
  char q[2];
} E;
typedef struct O
{
  int x0;
  char x4;
  char x5;
  char pp[2];
  E e[1];
} O;
static inline void e_init(E *p)
{
  p->a = 0;
  p->b = 0;
  p->c = 0;
}
O *FUN_0038d0b8(O *o)
{
  o->x0 = 0;
  {
    E *p = o->e;
    int n = 1 - 1;
    do
    {
      e_init(p);
      n--;
      p++;
    }
    while (n != -1);
  }
  o->x5 = 1;
  return o;
}
