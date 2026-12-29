// Os arquivos da versão de PSP no formato da de PS2: modelos (.vif), texturas (.tex) e o pacote (.LMP) que os guarda.
// Animações e sons já são iguais nas duas. Não depende do jogo: tests/test_port_psp.py usa sozinho.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace jlh::app {

using Bytes = std::vector<uint8_t>;

// Um .LMP inteiro. Lança std::runtime_error se há algo que não sabe converter.
Bytes lumpFromPsp(const Bytes& lump);

// Um .LMP do PS2 com estes textos no lugar dos ingleses, por tabela (sem o "~~U:") e chave. O que não estiver na lista fica como está.
Bytes lumpWithTexts(const Bytes& lump, const std::map<std::pair<std::string, std::string>, std::u16string>& texts);

// Uma fase: NOME.GOB, com o cenário, o script e os objetos, e NOME.TEX. `likeIt`: o .GOB de uma fase do PS2, de onde vêm os reflexos e a lista de músicas
// (o .VAT é o dela).
struct Level { Bytes gob, textures; };
Level levelFromPsp(const Bytes& gob, const Bytes& textures, const Bytes& likeIt);
// A fase do PS2 com o script da mesma fase no PSP, que segue para uma das novas.
Bytes levelWithScript(const Bytes& gob, const Bytes& fromPsp);
// Um .LMP do PS2 com linhas do PSP nas tabelas (.gdt): entram as que `wanted` aceita, na mesma ordem de lá; as que já existem são trocadas.
Bytes lumpWithRows(const Bytes& lump, const Bytes& fromPsp, bool (*wanted)(const std::string& row));
// O GAMETEXT.LMP do PS2 com um nome para as fases do PSP, sem o disco dele: o jogo dá por estragado o save de uma fase sem nome. Cada linha nova é `like` com `text`.
Bytes lumpWithNames(const Bytes& lump, const std::string& like, const std::vector<std::string>& rows, const std::string& text);
// Um .LMP do PS2 com os textos de outro idioma, que o disco já traz ("spanish", "german", "french" ou "italian"), no lugar dos ingleses. Onde falta tradução fica o inglês.
Bytes lumpInLanguage(const Bytes& lump, const std::string& language);
// O FRONTEND.LMP do PS2 com "Challenge Missions" na página de extras.
Bytes menuWithChallenges(const Bytes& lump);

}  // namespace jlh::app
