asm(".extern D_003F75F4, 2");
extern short D_003F75F4;
extern unsigned short D_003FAC30[2]; /* left_hero_down_timer: Temporizador do heroi da esquerda (240 -> 0 em ~4 s apos cair; 180 ao voltar) */
void FUN_00164e58(void)
{
  int i;
  D_003F75F4 = 240;
  for (i = 0; i < 2; i++)
  {
    D_003FAC30[i] = 240;
  }
}
