// Simulação da superfície da água: versão nativa da FUN_00100000, a única função do subsistema que não tem
// forma em C (assembly à mão, com 8 colunas por registrador MMI). Os outros arquivos do subsistema vêm de
// decomp/src sem alterações.
#include "../../decomp/include/function_names.h"
#pragma once

#include <cstdint>

namespace jlh::game {

constexpr int kWaterSize = 32;         // pontos por lado
constexpr int kWaterHeightStride = 40; // a linha de alturas tem 8 colunas de folga

// Um passo da simulação. height e velocity apontam para a linha 0; a linha -1 das duas grades também é
// lida e escrita, e a linha 31 só é lida (quem a preenche é a costura com a superfície vizinha).
// mask: 2 blocos de 16 linhas, uma palavra de 16 bits por coluna; o bit mais alto é a primeira linha do
// bloco, e a primeira linha do primeiro bloco é a -1. Bit 0 = sem água: a velocidade do ponto é zerada.
void water_step(int16_t (*height)[kWaterHeightStride], int16_t (*velocity)[kWaterSize],
                const uint16_t (*mask)[kWaterSize]);

}  // namespace jlh::game

extern "C" void water_grid_step(void* height, void* velocity, void* mask);
