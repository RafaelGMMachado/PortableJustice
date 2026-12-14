extern char D_006C2D60[];
int FUN_001cd120(int i, int j)
{
  char *new_var;
  new_var = (D_006C2D60 + (j * 8)) + (i * 0xB8);
  return *((int *) (((D_006C2D60 + (j * 8)) + (i * 0xB8)) + 0x90));
}
