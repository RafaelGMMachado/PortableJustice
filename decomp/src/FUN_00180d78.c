extern unsigned int D_003A57E0[];

void FUN_00180d78(unsigned int n, int set)
{
    unsigned int idx = n >> 5;
    if (set == 0) {
        D_003A57E0[idx] &= ~(1 << (n & 0x1F));
    } else {
        D_003A57E0[idx] |= 1 << (n & 0x1F);
    }
}
