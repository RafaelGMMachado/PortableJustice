// A triangulação das formas dos filmes (triangulate.cpp).
#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>

extern "C" {
extern uint32_t g_random;          // o estado do rand (0x003B04A8)
void lib_srand(uint32_t seed);  // srand
int32_t lib_rand();            // rand
// Contornos, quantos cantos tem cada um, os cantos (a partir do 1) e onde pôr os triângulos.
int32_t polygon_triangulate(int32_t contours, const int32_t* counts, double (*points)[2], int32_t (*triangles)[3]);
}

namespace jlh::game {
int run_triangles();
}
