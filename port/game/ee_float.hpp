// O float do console corta em direção ao zero e não tem denormais; o do PC arredonda para o mais próximo.
#pragma once
#include <xmmintrin.h>

// Liga o corte e zera os denormais na thread atual. Vale para o C de decomp/src, que é compilado com SSE.
inline void use_ee_float_rounding() {
    _MM_SET_ROUNDING_MODE(_MM_ROUND_TOWARD_ZERO);
    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
    _mm_setcsr(_mm_getcsr() | 0x0040);  // denormais lidos como zero
}
