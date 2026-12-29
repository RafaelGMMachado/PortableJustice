// O float do console corta em direção ao zero e não tem denormais; o do PC arredonda para o mais próximo.
#pragma once
#include <cfenv>
#include <xmmintrin.h>

// Liga o corte e zera os denormais na thread atual. Vale para o C de decomp/src, que é compilado com SSE;
// só a conversão de inteiro sem sinal para float passa pela x87, que tem o seu próprio modo (o fesetround muda os dois).
inline void use_ee_float_rounding() {
    std::fesetround(FE_TOWARDZERO);
    _MM_SET_ROUNDING_MODE(_MM_ROUND_TOWARD_ZERO);
    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
    _mm_setcsr(_mm_getcsr() | 0x0040);  // denormais lidos como zero
}
