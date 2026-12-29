/* Divisão e conversão de float com o resultado do EE também no PC. No console é a operação comum. No PC, dividir por
 * zero daria infinito ou NaN (no EE dá o maior float) e converter um valor grande demais daria sempre o menor inteiro
 * (no EE, o limite do lado do sinal).
 * EE_CONST: conta só entre constantes, que o compilador do console já fazia arredondando para o mais próximo. No PC, as
 * contas rodam cortando em direção ao zero, e o compilador não pode fazer nenhuma antes (-frounding-math). */
#ifndef JLH_EE_FLOAT_H
#define JLH_EE_FLOAT_H

#ifdef __mips__
#define EE_DIV(a, b) ((a) / (b))
#define EE_INT(x) ((int)(x))
#define EE_CONST(x) (x)
#else
static inline float ee_div(float a, float b)
{
    if (b != 0.0f)
        return a / b;
    return __builtin_signbit(a) != __builtin_signbit(b) ? -3.4028234663852886e38f : 3.4028234663852886e38f;
}
static inline int ee_int(float x)
{
    if (x >= 2147483648.0f)
        return 0x7FFFFFFF;
    if (x <= -2147483648.0f)
        return -0x7FFFFFFF - 1;
    return (int)x;
}
#define EE_DIV(a, b) ee_div(a, b)
#define EE_INT(x) ee_int(x)
#define EE_CONST(x) ({ static const float value_ = (x); value_; })
#endif

#endif /* JLH_EE_FLOAT_H */
