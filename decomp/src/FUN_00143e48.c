extern short D_004D5848[];

float FUN_00143e48(int x)
{
    int i = x >> 4;
    float f = (float)(x & 0xF) * 0.0625f;
    return ((float)D_004D5848[i & 0xFF] * (1.0f - f) + (float)D_004D5848[(i + 1) & 0xFF] * f) * 0.000030517578f;
}
