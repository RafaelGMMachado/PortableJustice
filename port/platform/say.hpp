// As mensagens das ferramentas saem em português no Windows em português, e em inglês nos outros.
#pragma once

namespace jlh {

inline bool g_portuguese = true;  // o jogo, que divide código com elas, escreve jogo.log em português
inline const char* say(const char* english, const char* portuguese) { return g_portuguese ? portuguese : english; }

}  // namespace jlh
