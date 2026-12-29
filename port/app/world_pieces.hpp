// A reserva das texturas do cenário já decodificadas, em pedaços de 4 KB. A do console tem 5 MB, e com a imagem mais larga que 4:3 não basta: a daqui
// continua numa segunda área, fora da memória do jogo (kExtra, em console.hpp).
#pragma once

#include "console.hpp"

namespace jlh::app {

struct Piece {  // de quem é cada pedaço, e o próximo do mesmo dono
    uint32_t texture;
    uint32_t next;
};
constexpr int kGamePieces = 0x500, kPieces = kGamePieces + (kExtraSize >> 12);
extern Piece g_extraPieces[kPieces - kGamePieces];

inline Piece& pieceAt(int index) { return index < kGamePieces ? (&at<Piece>(0x006B45C0))[index] : g_extraPieces[index - kGamePieces]; }
// O endereço dos dados, e o caminho de volta.
inline uint32_t pieceData(int index) {
    return index < kGamePieces ? static_cast<uint32_t>(word(0x003FB11C)) + (static_cast<uint32_t>(index) << 12) : kExtra + 0x70 + (static_cast<uint32_t>(index - kGamePieces) << 12);
}
inline int pieceOf(uint32_t data) {
    return isExtra(data) ? kGamePieces + static_cast<int>((data - kExtra) >> 12) : static_cast<int>((data - static_cast<uint32_t>(word(0x003FB11C))) >> 12);
}
// Nenhuma textura está pronta; o jogo pede de novo as que usar.
void forgetPieces();

}  // namespace jlh::app
