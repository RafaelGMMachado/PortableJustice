/* Copia a matriz 4x4 devolvida pela VU0, transposta, e dispara a próxima conta (vcallms 0xBE8).
 * Sequência de VU0/MMI sem equivalente em C: um asm só; o prólogo vem dos registradores declarados. */

#ifndef __mips__
/* O microprograma 0xBE8 da VU0 ainda não tem versão em C. Fora do EE a chamada vai para um
 * símbolo que não existe, para o port parar na ligação em vez de errar calado. */
extern void FUN_0031b2e0_vu0_sem_versao_nativa(void **, void **);
#endif

void FUN_0031b2e0(void **in, void **out)
{
#ifdef __mips__
    asm volatile(
        "lw $22, 0x0($4)\n"
        "lw $23, 0x4($4)\n"
        "lw $24, 0x8($4)\n"
        "lw $25, 0xC($4)\n"
        "qmfc2.i $8, $vf1\n"
        "qmfc2.ni $9, $vf2\n"
        "qmfc2.ni $10, $vf3\n"
        "pxor $11, $11, $11\n"
        "qmfc2.ni $16, $vf5\n"
        "qmfc2.ni $17, $vf6\n"
        "qmfc2.ni $18, $vf7\n"
        "pxor $19, $19, $19\n"
        "pextlw $12, $9, $8\n"
        "lqc2 $vf1, 0x0($22)\n"
        "pextuw $13, $9, $8\n"
        "lqc2 $vf2, 0x0($23)\n"
        "pextlw $14, $11, $10\n"
        "lqc2 $vf3, 0x0($24)\n"
        "pextuw $15, $11, $10\n"
        "lqc2 $vf4, 0x0($25)\n"
        "pcpyld $8, $14, $12\n"
        "lqc2 $vf5, 0x10($22)\n"
        "pcpyud $9, $12, $14\n"
        "lqc2 $vf6, 0x10($23)\n"
        "pcpyld $10, $15, $13\n"
        "lqc2 $vf7, 0x10($24)\n"
        "pcpyud $11, $13, $15\n"
        "lqc2 $vf8, 0x10($25)\n"
        "vcallms 0xBE8\n"
        "lw $24, 0x0($5)\n"
        "pextlw $20, $17, $16\n"
        "lw $25, 0x4($5)\n"
        "pextuw $21, $17, $16\n"
        "sq $8, 0x0($24)\n"
        "pextlw $22, $19, $18\n"
        "sq $9, 0x0($25)\n"
        "pextuw $23, $19, $18\n"
        "lw $8, 0x8($5)\n"
        "pcpyld $16, $22, $20\n"
        "lw $9, 0xC($5)\n"
        "pcpyud $17, $20, $22\n"
        "sq $10, 0x0($8)\n"
        "pcpyld $18, $23, $21\n"
        "sq $11, 0x0($9)\n"
        "pcpyud $19, $21, $23\n"
        "sq $16, 0x10($24)\n"
        "sq $17, 0x10($25)\n"
        "sq $18, 0x10($8)\n"
        "sq $19, 0x10($9)\n"
        : : : "$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23", "memory");
#else
    FUN_0031b2e0_vu0_sem_versao_nativa(in, out);
#endif
}
