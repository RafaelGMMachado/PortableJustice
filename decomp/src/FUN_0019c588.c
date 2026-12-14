extern int FUN_0031c488(void);
extern float FUN_0031c490(void);
int FUN_0019c588(void)
{
  int base = FUN_0031c488();
  int t;
  if ((FUN_0031c488() * FUN_0031c490()) >= 0.0f)
  {
    int u = FUN_0031c488();
    t = (u * FUN_0031c490()) + 0.5f;
  }
  else
  {
    int u = FUN_0031c488();
    t = (u * FUN_0031c490()) - 0.5f;
  }
  return base - ((int) t);
}
