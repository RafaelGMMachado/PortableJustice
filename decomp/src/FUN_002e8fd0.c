extern void FUN_002cae10(void *, char *);
extern char D_003E8480[];
struct S
{
  char pad0[1172];
  int h;
  char pad1[20];
  int a;
  int b;
  char pad2[8];
  int c;
  int j;
  char pad3[4];
  int i;
  char pad4[4];
  int k;
  char pad5[4];
  int d;
  int e;
  int f;
};
void FUN_002e8fd0(struct S *o)
{
  int one = 1;
  o->b = o->a;
  o->a = 9;
  o->d = 200;
  o->e = 109;
  o->f = 48;
  o->c = 0;
  o->k = 0;
  o->h = one;
  o->j = 0;
  o->i = one;
  FUN_002cae10(o, D_003E8480);
}
