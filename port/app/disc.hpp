#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace jlh::app {

// O disco do usuário: a imagem dele (.iso) ou a pasta com os arquivos extraídos. Devolve o que há de errado; vazio se é o jogo.
std::string openDisc(const std::filesystem::path& disc);
// Opcional: a imagem (.iso) da versão de PSP, ou a pasta com os arquivos dela. O que só existe lá entra na lista do disco, já convertido. Chamar depois de openDisc.
std::string openExtras(const std::filesystem::path& disc);
std::string checkExtras(const std::filesystem::path& disc);  // só confere se o disco de PSP serve; pode ser em outra thread
// Opcional: a imagem (.iso) da versão de Xbox, ou a pasta com os arquivos dela. Só os vídeos dela são usados, no lugar dos mesmos do PS2. Depois de openDisc.
std::string openMovies(const std::filesystem::path& disc);
std::string checkMovies(const std::filesystem::path& disc);  // como checkExtras
bool hasMovies();
struct Language;
std::string useLanguage(const Language& language);            // os textos do jogo; depois dos extras. Devolve o que há de errado no arquivo da tradução
void nameExtras();                                            // sem eles: os saves de uma fase do PSP dizem o que falta; depois do idioma
bool hasExtras();                                             // entraram?
bool onDisc(const std::string& name);                    // idem: existe?
std::vector<uint8_t> discFile(const std::string& name);  // "NOME.EXT;1" inteiro
bool fromXbox();                       // o disco aberto é o de Xbox
std::vector<uint8_t> xboxProgram();  // o default.xbe dele
struct DiscReader {  // para ler aos poucos, com o arquivo só para si; `read` lança std::runtime_error
    size_t size = 0;
    std::function<void(size_t at, size_t count, uint8_t* to)> read;
};
DiscReader discReader(const std::string& name);
void readDisc(uint32_t sector, uint32_t count, uint8_t* to);  // setores de 2 KB
void listDisc();                                         // a tabela em que o jogo procura os arquivos dele

}  // namespace jlh::app
