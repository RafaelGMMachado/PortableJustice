void FUN_0031b278(int n)
{
    int v[2];

    v[0] = 0x3F800000;
    v[1] = 0x3F000000;
    asm(
        "ctc2.i %0,$vi1\n"
        "lw $8,%1\n"
        "lw $9,%2\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "pextlw $8,$8,$8\n"
        "vlqi.xyzw $vf9,($vi1++)\n"
        "pextlw $9,$9,$9\n"
        "vlqi.xyzw $vf10,($vi1++)\n"
        "pextlw $8,$8,$8\n"
        "vlqi.xyzw $vf11,($vi1++)\n"
        "pextlw $9,$9,$9\n"
        "vlqi.xyzw $vf12,($vi1++)\n"
        "vlqi.xyzw $vf13,($vi1++)\n"
        "qmtc2.ni $8,$vf31\n"
        "qmtc2.ni $9,$vf30\n"
        : : "r"(n * 9), "m"(v[0]), "m"(v[1]) : "$8", "$9", "memory");
}
