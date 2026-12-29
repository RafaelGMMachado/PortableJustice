// A matemática da libm do console (newlib, derivada da fdlibm da Sun) que o C de decomp/src chama pelo
// endereço, e a conversão de float para inteiro sem sinal da libgcc. Não são as do PC porque o último bit
// importa: a câmera acumula esses valores quadro a quadro. Valem com o corte de ee_float.hpp ligado.
// Só o que o jogo pode pedir foi refeito: sem errno, e o estouro da potência (que no console não vira infinito)
// não é igual ao original. Conferido contra o executável em tests/test_port_camera.py.
#include "../../decomp/include/function_names.h"
#include <cstdint>

namespace {

inline float word(uint32_t bits) { return __builtin_bit_cast(float, bits); }
inline uint32_t bits(float value) { return __builtin_bit_cast(uint32_t, value); }
inline float cut(float value) { return word(bits(value) & 0xFFFFF000u); }
// Impede o compilador de calcular em tempo de compilação, com arredondamento para o mais próximo.
inline float runtime(uint32_t pattern) {
    volatile uint32_t v = pattern;
    return word(v);
}
inline float absolute(float value) { return word(bits(value) & 0x7FFFFFFFu); }

// sqrtf da libm, que calcula bit a bit e arredonda para o mais próximo. Não é a instrução sqrt.s, que corta.
float library_root(float x) {
    const uint32_t hx = bits(x);
    int m = static_cast<int>(hx >> 23);
    uint32_t ix = hx;
    if ((hx & 0x7FFFFFFF) == 0) return x;
    if (m == 0) {
        int i = 0;
        for (; !(ix & 0x00800000); ++i) ix <<= 1;
        m = 1 - i;
    }
    m -= 0x7F;
    ix = (ix & 0x007FFFFF) | 0x00800000;
    ix <<= m & 1;
    m >>= 1;
    ix <<= 1;
    uint32_t q = 0, s = 0;
    for (uint32_t r = 0x01000000; r; r >>= 1) {
        const uint32_t next = s + r;
        if (ix >= next) {
            s = next + r;
            ix -= next;
            q += r;
        }
        ix <<= 1;
    }
    if (ix) q += q & 1;
    return word((q >> 1) + 0x3F000000 + (static_cast<uint32_t>(m) << 23));
}

// Numerador e denominador de arcsen (e_acosf.c).
float asin_ratio(float z) {
    const float p = z * (word(0x3e2aaaab) +
                         z * (word(0xbea6b090) +
                              z * (word(0x3e4e0aa8) +
                                   z * (word(0xbd241146) + z * (word(0x3a4f7f04) + z * word(0x3811ef08))))));
    const float q =
        1.0f + z * (word(0xc019d139) + z * (word(0x4001572d) + z * (word(0xbf303361) + z * word(0x3d9dc62e))));
    return p / q;
}

float atan_positive_or_not(float x) {  // s_atanf.c
    static const uint32_t high[4] = {0x3eed6338, 0x3f490fda, 0x3f7b985e, 0x3fc90fda};
    static const uint32_t low[4] = {0x31ac3769, 0x33222168, 0x33140fb4, 0x33a22168};
    static const uint32_t at[11] = {0x3eaaaaab, 0xbe4ccccd, 0x3e124925, 0xbde38e38, 0x3dba2e6e, 0xbd9d8795,
                                    0x3d886b35, 0xbd6ef16b, 0x3d4bda59, 0xbd15a221, 0x3c8569d7};
    const uint32_t hx = bits(x), ix = hx & 0x7FFFFFFF;
    const bool negative = hx >> 31;
    if (ix >= 0x50800000) {
        const float big = runtime(high[3]) + runtime(low[3]);
        return negative ? -big : big;
    }
    int id = -1;
    if (ix < 0x3ee00000) {
        if (ix < 0x31000000 && runtime(0x7149f2ca) + x > 1.0f) return x;
    } else {
        x = absolute(x);
        if (ix < 0x3f980000) {
            if (ix < 0x3f300000) {
                id = 0;
                x = (2.0f * x - runtime(0x3f800000)) / (2.0f + x);
            } else {
                id = 1;
                x = (x - 1.0f) / (x + 1.0f);
            }
        } else if (ix < 0x401c0000) {
            id = 2;
            x = (x - 1.5f) / (1.0f + 1.5f * x);
        } else {
            id = 3;
            x = -1.0f / x;
        }
    }
    const float z = x * x, w = z * z;
    const float s1 =
        z * (word(at[0]) +
             w * (word(at[2]) + w * (word(at[4]) + w * (word(at[6]) + w * (word(at[8]) + w * word(at[10]))))));
    const float s2 =
        w * (word(at[1]) + w * (word(at[3]) + w * (word(at[5]) + w * (word(at[7]) + w * word(at[9])))));
    if (id < 0) return x - x * (s1 + s2);
    const float result = word(high[id]) - ((x * (s1 + s2) - word(low[id])) - x);
    return negative ? -result : result;
}

// Seno e cosseno de x + y, com |x| até pi/4 (k_sinf.c e k_cosf.c).
float kernel_sin(float x, float y) {
    if ((bits(x) & 0x7FFFFFFF) < 0x32000000) return x;
    const float z = x * x, v = z * x;
    const float r = word(0x3c088889) +
                    z * (word(0xb9500d01) + z * (word(0x3638ef1b) + z * (word(0xb2d72f34) + z * word(0x2f2ec9d3))));
    if (y == 0.0f) return x + v * (word(0xbe2aaaab) + z * r);
    return x - ((z * (0.5f * y - v * r) - y) - v * word(0xbe2aaaab));
}
float kernel_cos(float x, float y) {
    const uint32_t ix = bits(x) & 0x7FFFFFFF;
    if (ix < 0x32000000) return 1.0f;
    const float z = x * x;
    const float r = z * (word(0x3d2aaaab) +
                         z * (word(0xbab60b61) +
                              z * (word(0x37d00d01) +
                                   z * (word(0xb493f27c) + z * (word(0x310f74f6) + z * word(0xad47d74e))))));
    if (ix < 0x3e99999a) return 1.0f - (0.5f * z - (z * r - x * y));
    const float qx = ix > 0x3f480000 ? 0.28125f : word(ix - 0x01000000);
    const float hz = 0.5f * z - qx, a = 1.0f - qx;
    return a - (hz - (z * r - x * y));
}

// Tira de x os quartos de volta: devolve quantos e deixa o resto em y[0] + y[1] (e_rem_pio2f.c). Só até 32 deles
// (uns 50 radianos): o jogo gira a imagem em menos de duas voltas.
int quarter_turns(float x, float (&y)[2]) {
    static const uint32_t near[32] = {
        0x3fc90f00, 0x40490f00, 0x4096cb00, 0x40c90f00, 0x40fb5300, 0x4116cb00, 0x412fed00, 0x41490f00,
        0x41623100, 0x417b5300, 0x418a3a00, 0x4196cb00, 0x41a35c00, 0x41afed00, 0x41bc7e00, 0x41c90f00,
        0x41d5a000, 0x41e23100, 0x41eec200, 0x41fb5300, 0x4203f200, 0x420a3a00, 0x42108300, 0x4216cb00,
        0x421d1400, 0x42235c00, 0x4229a500, 0x422fed00, 0x42363600, 0x423c7e00, 0x4242c700, 0x42490f00};
    const float first = runtime(0x3fc90f80), first_rest = runtime(0x37354443);
    const float second = runtime(0x37354400), second_rest = runtime(0x2e85a308);
    const float third = runtime(0x2e85a300), third_rest = runtime(0x248d3132);
    const uint32_t hx = bits(x), ix = hx & 0x7FFFFFFF;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = 0.0f;
        return 0;
    }
    if (ix < 0x4016cbe4) {
        const bool close = (ix & 0xFFFFFFF0) == 0x3fc90fd0;
        const float rest = close ? second_rest : first_rest;
        if (!(hx >> 31)) {
            const float z = close ? x - first - second : x - first;
            y[0] = z - rest;
            y[1] = (z - y[0]) - rest;
            return 1;
        }
        const float z = close ? x + first + second : x + first;
        y[0] = z + rest;
        y[1] = (z - y[0]) + rest;
        return -1;
    }
    float t = absolute(x);
    const int n = static_cast<int>(t * runtime(0x3f22f984) + 0.5f);
    const float turns = static_cast<float>(n);
    float r = t - turns * first, w = turns * first_rest;
    y[0] = r - w;
    if (n >= 32 || (ix & 0xFFFFFF00) == near[n - 1]) {
        const int exponent = static_cast<int>(ix >> 23);
        const auto lost = [&] { return exponent - static_cast<int>(bits(y[0]) >> 23 & 0xFF); };
        if (lost() > 8) {
            t = r;
            w = turns * second;
            r = t - w;
            w = turns * second_rest - ((t - r) - w);
            y[0] = r - w;
            if (lost() > 25) {
                t = r;
                w = turns * third;
                r = t - w;
                w = turns * third_rest - ((t - r) - w);
                y[0] = r - w;
            }
        }
    }
    y[1] = (r - y[0]) - w;
    if (!(hx >> 31)) return n;
    y[0] = -y[0];
    y[1] = -y[1];
    return -n;
}

}  // namespace

extern "C" {

// sqrtf
float lib_sqrtf(float x) { return x < 0.0f ? 0.0f : library_root(x); }

// acosf
float lib_acosf(float x) {
    const uint32_t hx = bits(x), ix = hx & 0x7FFFFFFF;
    const float pi = runtime(0x40490fda), half_high = runtime(0x3fc90fda), half_low = runtime(0x33a22168);
    if (ix == 0x3f800000) return hx >> 31 ? word(0x40490fdb) : 0.0f;
    if (ix > 0x3f800000) return 0.0f;
    if (ix < 0x3f000000) {
        if (ix <= 0x23000000) return word(0x3fc90fdb);
        const float r = asin_ratio(x * x);
        return half_high - (x - (half_low - x * r));
    }
    if (hx >> 31) {
        const float z = (1.0f + x) * 0.5f, s = library_root(z);
        const float w = asin_ratio(z) * s - half_low;
        return pi - 2.0f * (s + w);
    }
    const float z = (1.0f - x) * 0.5f, s = library_root(z), df = cut(s);
    const float c = (z - df * df) / (s + df);
    const float w = asin_ratio(z) * s + c;
    return 2.0f * (df + w);
}

// atan2f
float lib_atan2f(float y, float x) {
    const uint32_t hx = bits(x), hy = bits(y), ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    if (hx == 0x3f800000) return atan_positive_or_not(y);
    const int m = (hy >> 31) | ((hx >> 30) & 2);
    if (iy == 0) {
        if (m < 2) return y;
        return word(m == 2 ? 0x40490fda : 0xc0490fda);
    }
    if (ix == 0) return word(hy >> 31 ? 0xbfc90fdb : 0x3fc90fdb);
    const int k = static_cast<int>(iy - ix) >> 23;
    float z;
    if (k > 60)
        z = word(0x3fc90fdc);
    else if ((hx >> 31) && k < -60)
        z = 0.0f;
    else
        z = atan_positive_or_not(absolute(y / x));
    const float pi = runtime(0x40490fda), pi_low = runtime(0x34222168);
    switch (m) {
        case 0: return z;
        case 1: return word(bits(z) ^ 0x80000000u);
        case 2: return pi - (z - pi_low);
        default: return (z - pi_low) - pi;
    }
}

// powf, para base positiva ou zero
float lib_powf(float x, float y) {
    const uint32_t hx = bits(x), hy = bits(y), iy = hy & 0x7FFFFFFF;
    uint32_t ix = hx & 0x7FFFFFFF;
    if (iy < 0x00800000) return 1.0f;
    if (ix < 0x00800000 && (hy >> 31)) return word(0xff800000);  // erro da libm: -HUGE
    if (hy == 0x3f800000) return x;
    if (hy == 0xbf800000) return 1.0f / x;
    if (hy == 0x40000000) return x * x;
    if (hy == 0x3f000000 && !(hx >> 31)) return library_root(x);
    if (ix < 0x00800000 || (hx >> 31)) return 0.0f;
    float ax = x;
    if (ix == 0x3f800000) return hy >> 31 ? 1.0f / ax : ax;

    int n = static_cast<int>(ix >> 23) - 0x7F;
    const uint32_t j = ix & 0x007FFFFF;
    ix = j | 0x3F800000;
    int k;
    if (j <= 0x1cc471) {
        k = 0;
    } else if (j < 0x5db3d7) {
        k = 1;
    } else {
        k = 0;
        n += 1;
        ix -= 0x00800000;
    }
    ax = word(ix);
    const float bp = k ? 1.5f : 1.0f;
    const float dp_h = k ? word(0x3f15c000) : 0.0f, dp_l = k ? word(0x35d1cfdc) : 0.0f;

    float u = ax - bp;
    float v = 1.0f / (ax + bp);
    const float s = u * v, s_h = cut(s);
    float t_h = word(((ix >> 1) | 0x20000000) + 0x00040000 + (static_cast<uint32_t>(k) << 21));
    float t_l = ax - (t_h - bp);
    const float s_l = v * ((u - s_h * t_h) - s_h * t_l);
    float s2 = s * s;
    float r = s2 * s2 *
              (word(0x3f19999a) +
               s2 * (word(0x3edb6db7) +
                     s2 * (word(0x3eaaaaab) +
                           s2 * (word(0x3e8ba305) + s2 * (word(0x3e6c3255) + s2 * word(0x3e53f142))))));
    r += s_l * (s_h + s);
    s2 = s_h * s_h;
    t_h = cut(3.0f + s2 + r);
    t_l = r - ((t_h - 3.0f) - s2);
    u = s_h * t_h;
    v = s_l * t_h + t_l * s;
    const float p_h0 = cut(u + v);
    const float p_l0 = v - (p_h0 - u);
    const float z_h = word(0x3f763800) * p_h0;
    const float z_l = word(0x369dc3a0) * p_h0 + p_l0 * word(0x3f76384f) + dp_l;
    float t = static_cast<float>(n);
    const float t1 = cut(((z_h + z_l) + dp_h) + t);
    const float t2 = z_l - (((t1 - t) - dp_h) - z_h);

    const float y1 = cut(y);
    const float p_l = (y - y1) * t1 + y * t2;
    float p_h = y1 * t1;
    float z = p_l + p_h;
    int32_t zj = static_cast<int32_t>(bits(z));
    if (zj > 0x43000000) return word(0x7F7FFFFF);                  // estouro
    if ((zj & 0x7FFFFFFF) > 0x43160000) return 0.0f;              // abaixo do menor float
    const int32_t i = zj & 0x7FFFFFFF;
    int shift = (i >> 23) - 0x7F;
    n = 0;
    if (i > 0x3f000000) {
        n = zj + (0x00800000 >> (shift + 1));
        shift = ((n & 0x7FFFFFFF) >> 23) - 0x7F;
        t = word(static_cast<uint32_t>(n & ~(0x007FFFFF >> shift)));
        n = ((n & 0x007FFFFF) | 0x00800000) >> (23 - shift);
        if (zj < 0) n = -n;
        p_h -= t;
    }
    t = cut(p_l + p_h);
    u = t * word(0x3f317200);
    v = (p_l - (t - p_h)) * word(0x3f317218) + t * word(0x35bfbe8c);
    z = u + v;
    const float w = v - (z - u);
    t = z * z;
    const float c = z - t * (word(0x3e2aaaab) +
                             t * (word(0xbb360b61) +
                                  t * (word(0x388ab355) + t * (word(0xb5ddea0e) + t * word(0x3331bb4c)))));
    r = (z * c) / (c - 2.0f) - (w + z * w);
    z = 1.0f - (r - z);
    zj = static_cast<int32_t>(bits(z)) + (n << 23);
    if ((zj >> 23) <= 0) return 0.0f;
    return word(static_cast<uint32_t>(zj));
}

// cosf e sinf
float lib_cosf(float x) {
    float y[2];
    switch (quarter_turns(x, y) & 3) {
        case 0: return kernel_cos(y[0], y[1]);
        case 1: return -kernel_sin(y[0], y[1]);
        case 2: return -kernel_cos(y[0], y[1]);
        default: return kernel_sin(y[0], y[1]);
    }
}
float lib_sinf(float x) {
    float y[2];
    switch (quarter_turns(x, y) & 3) {
        case 0: return kernel_sin(y[0], y[1]);
        case 1: return kernel_cos(y[0], y[1]);
        case 2: return -kernel_sin(y[0], y[1]);
        default: return -kernel_cos(y[0], y[1]);
    }
}

// float para inteiro sem sinal (libgcc)
uint32_t lib_fixunssfsi(float x) {
    if (!(x >= 1.0f)) return 0;
    if (x >= 4294967296.0f) return 0xFFFFFFFFu;
    return static_cast<uint32_t>(x);
}

}
