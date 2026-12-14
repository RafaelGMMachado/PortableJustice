/* Hypothesis: maps a single button-mask bit to a button index (-1 if unknown). */
int FUN_00164d40(int mask)
{
    if (mask == 0x80) return 0x7D;
    if (mask == 0x20) return 0x7B;
    if (mask == 0x10) return 0x7C;
    if (mask == 0x40) return 0x7E;
    if (mask == 0x8000) return 0x7F;
    if (mask == 0x2000) return 0x80;
    if (mask == 0x1000) return 0x81;
    if (mask == 0x4000) return 0x82;
    if (mask == 4) return 0x83;
    if (mask == 1) return 0x84;
    if (mask == 8) return 0x85;
    if (mask == 2) return 0x86;
    return -1;
}
