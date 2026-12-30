// Uma tradução feita fora do disco (port/languages/*.txt): o arquivo e as letras que faltam nas fontes do jogo. Não depende do jogo:
// tests/test_port_translation.py usa sozinho.
#pragma once

#include <filesystem>
#include <map>
#include <string>
#include <utility>

#include "psp.hpp"
#include "settings.hpp"

namespace jlh::app {

struct Translation {
    std::u16string name, letters;  // como aparece na lista de idiomas; todas as letras que os textos usam, sem repetir
    std::map<std::pair<std::string, std::string>, std::u16string> texts;  // por tabela (sem o "~~U:") e chave
};
// O arquivo, em UTF-8. Lança std::runtime_error, com o número da linha, se algo não está certo.
Translation readTranslation(const std::string& file);

// O FONT.LMP com as letras de `wanted` que ele não tem, montadas com as partes das outras, no lugar das que não estão em `wanted`.
struct Fonts {
    Bytes lump;
    std::u16string missing;  // as que não deu para montar em alguma das fontes
};
Fonts fontsWithLetters(const Bytes& lump, std::u16string wanted);

// O STATS.LMP com o "rank " da lista de poderes e o " points" da contagem trocados: os dois estão escritos no próprio filme, fora das tabelas. Só com um
// texto do mesmo tamanho do de lá.
Bytes lumpWithMovieWords(Bytes lump, const Translation& words);

void addLanguages(const std::filesystem::path& folder);  // cada .txt da pasta entra em g_languages, com o nome do arquivo na configuração
// Os textos que o port escreve, da tabela "port" do arquivo, onde a chave é o texto em inglês. Em Latin-1, como as fontes; o que falta fica em inglês.
void useOurs(const Translation& translation);
std::string ours(const std::string& english);

}  // namespace jlh::app
