// As mensagens das ferramentas (ImportSaves, CreateTexturePack) saem em português no Windows em português, e em inglês nos outros.
#pragma once

namespace jlh {

inline bool g_portuguese = false;  // o jogo, que divide código com elas, escreve game.log sempre em inglês
inline const char* say(const char* english, const char* portuguese) { return g_portuguese ? portuguese : english; }

}  // namespace jlh
