/* Par da FUN_00380b78 no crtstuff: retira o registro da tabela de exceções (hipótese). */
extern char D_003B17BC[];
extern void FUN_003492c0(void *);

void func_00380B90(void)
{
    FUN_003492c0(D_003B17BC);
}
