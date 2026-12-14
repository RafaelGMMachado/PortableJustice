struct V2
{
  float x;
  float y;
} __attribute__((packed, aligned(4)));
struct V2 *FUN_002b6ab8(struct V2 *out, char *o)
{
  struct V2 r;
  char *new_var;
  unsigned short new_var2;
  r.x = -1.0f;
  r.y = -1.0f;
  if ((*((unsigned char *) (o + 0x88))) < 0x10)
  {
    new_var2 = 8;
    r.x = *((int *) ((o + ((*((unsigned char *) (o + 0x88))) * new_var2)) + new_var2));
    new_var = o + ((*((unsigned char *) (o + 0x88))) * new_var2);
    r.y = *((int *) (new_var + 12));
  }
  *out = r;
  return out;
}
