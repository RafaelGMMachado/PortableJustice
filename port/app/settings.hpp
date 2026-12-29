// O arquivo de configuração do jogo aberto com dois cliques: "nome = valor", um por linha, e # para comentários.
#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "buttons.hpp"

namespace jlh::app {

// Os idiomas dos textos: em configuracao.txt, na tela (em Latin-1, como as fontes do jogo) e a coluna das tabelas do jogo, nos que o disco traz. Os outros vêm de um
// arquivo cada, e entram na lista em addLanguages (translation.hpp).
struct Language {
    std::string setting, label, column;
    std::filesystem::path file{};
};
inline std::vector<Language> g_languages = {{"ingles", "English", "english"}, {"espanhol", "Espa\xF1ol", "spanish"}, {"alemao", "Deutsch", "german"},
                                            {"frances", "Fran\xE7" "ais", "french"}, {"italiano", "Italiano", "italian"}};

struct Settings {
    static constexpr int kNoLimit = -1;
    bool fullScreen = true;          // uma janela sem borda do tamanho da tela
    int rate = 0;                    // imagens por segundo; 0: as da tela
    bool vsync = true;
    int width = 1280, height = 720;  // da janela
    int left = 0, top = 0;
    bool maximized = false;          // e volta a este tamanho e lugar
    bool placed = false;             // senão o Windows escolhe o lugar
    int scale = 0;                   // 0: a que o monitor pede
    double widest = 0;               // 0: a da tela, até 21:9
    float sharpness = 0.3f;
    bool trail = true, heat = true;  // o rastro do quadro anterior e as ondas de calor
    bool lighting = false;           // luz do que brilha sobre a cena
    int voice = 100;                 // volume das falas, em %
    ButtonStyle buttons = ButtonStyle::automatic;
    bool padSecond = false;          // com um controle só, ele é do jogador 2, e o 1 fica no teclado
    int language = 0;                // em g_languages
    std::string disc, extras, movies, controls, saves;  // vazios: procurar
    std::string packs;                          // de texturas, em ordem (textures::Packs::chosenText)
};

constexpr const char* kSettingsText =
    "# Configuração do Portable Justice. Apague este arquivo para voltar ao padrão.\n"
    "\n"
    "# Começar em tela cheia (uma janela sem borda do tamanho da tela): sim ou nao. No jogo, Alt+Enter ou F11 troca.\n"
    "tela_cheia = sim\n"
    "\n"
    "# Tamanho da janela, fora da tela cheia, e \"maximizada\" depois dele se ela estava assim. O jogo guarda aqui o último.\n"
    "janela = 1280x720\n"
    "\n"
    "# Lugar da janela, como 100,50. O jogo guarda aqui o último. Vazio: o Windows escolhe.\n"
    "posicao =\n"
    "\n"
    "# Resolução do desenho, em vezes a do PS2: auto, 1, 2, 4 ou 8.\n"
    "escala = auto\n"
    "\n"
    "# Proporção da imagem durante o jogo: auto (a da tela), 4:3, 16:9, 16:10, 21:9 ou 32:9.\n"
    "proporcao = auto\n"
    "\n"
    "# Nitidez, de 0 a 1.\n"
    "nitidez = 0.3\n"
    "\n"
    "# Quadros por segundo: auto (os da tela), 60, 120, 144, 240 ou livre (sem limite). O jogo anda sempre a 60 passos; o resto são imagens entre eles.\n"
    "quadros = auto\n"
    "\n"
    "# Esperar a tela para mostrar cada imagem: sim ou nao. Com sim, não saem mais imagens do que a tela mostra; com nao, a imagem pode aparecer cortada.\n"
    "vsync = sim\n"
    "\n"
    "# Rastro da imagem anterior, quando a câmera muda de distância: sim ou nao.\n"
    "rastro = sim\n"
    "\n"
    "# Ondas de calor, que tremem o que está atrás: sim ou nao.\n"
    "calor = sim\n"
    "\n"
    "# Iluminação extra, que o jogo original não tem: explosões e brilhos clareiam o que está perto. sim ou nao.\n"
    "iluminacao = nao\n"
    "\n"
    "# Volume das falas durante o jogo, de 0 a 100, além do volume dos efeitos, que é do próprio jogo.\n"
    "falas = 100\n"
    "\n"
    "# Botões que aparecem nos textos: auto (o que você usou por último), teclado, xbox, playstation ou ps2.\n"
    "botoes = auto\n"
    "\n"
    "# De quem é o controle quando só há um: jogador1 (junto com o teclado) ou jogador2 (o teclado fica com o jogador 1).\n"
    "# Com dois controles, o primeiro é do jogador 1 e o segundo, do 2, que entra apertando Start.\n"
    "controle_unico = jogador1\n"
    "\n"
    "# Idioma dos textos do jogo: ingles, portugues, espanhol, alemao, frances ou italiano. As vozes são sempre em inglês. Nos quatro últimos, que são\n"
    "# os do disco, o que ele não traduz também. O nome de outro arquivo da pasta languages, sem o .txt, também serve.\n"
    "idioma = ingles\n"
    "\n"
    "# Imagem do disco (.iso) ou pasta com os arquivos dele (a que tem GAME dentro). Vazio: procurar perto do programa.\n"
    "jogo =\n"
    "\n"
    "# Opcional: imagem do disco (.iso) da versão de PSP, ou pasta com os arquivos dele (a que tem PSP_GAME dentro), para o que só existe nela.\n"
    "psp =\n"
    "\n"
    "# Opcional: imagem do disco (.iso) da versão de Xbox, ou pasta com os arquivos dele (a que tem res dentro), para os vídeos dela, que têm mais qualidade.\n"
    "xbox =\n"
    "\n"
    "# Pacotes de texturas, da pasta textures ao lado deste arquivo: o de cima vem primeiro, com | entre eles e * antes dos desligados.\n"
    "texturas =\n"
    "\n"
    "# Arquivo de teclado e controle. Vazio: controles.cfg ao lado do programa ou o padrão.\n"
    "controles =\n"
    "\n"
    "# Pasta dos saves. Vazio: saves, ao lado deste arquivo.\n"
    "saves =\n";

inline bool parseButtons(const std::string& value, ButtonStyle& out) {
    if (value == "auto") out = ButtonStyle::automatic;
    else if (value == "teclado") out = ButtonStyle::keys;
    else if (value == "xbox") out = ButtonStyle::xbox;
    else if (value == "playstation") out = ButtonStyle::playstation;
    else if (value == "ps2") out = ButtonStyle::ps2;
    else return false;
    return true;
}

constexpr int kRates[] = {0, 60, 120, 144, 240, Settings::kNoLimit};
inline std::string rateText(int rate) { return !rate ? "auto" : rate < 0 ? "livre" : std::to_string(rate); }

// Devolve o que está errado, com o número da linha; vazio se está tudo certo.
inline std::string parseSettings(const std::string& text, Settings& out) {
    const auto trim = [](std::string s) {
        const size_t first = s.find_first_not_of(" \t\r"), last = s.find_last_not_of(" \t\r");
        return first == std::string::npos ? std::string() : s.substr(first, last - first + 1);
    };
    const size_t mark = text.compare(0, 3, "\xEF\xBB\xBF") ? 0 : 3;  // o Bloco de Notas pode pôr
    int number = 0;
    for (size_t at = mark; at < text.size(); ) {
        const size_t end = std::min(text.find('\n', at), text.size());
        const std::string line = trim(text.substr(at, end - at));
        at = end + 1, ++number;
        if (line.empty() || line[0] == '#') continue;
        const size_t equal = line.find('=');
        const std::string name = trim(line.substr(0, equal)), value = equal == std::string::npos ? "" : trim(line.substr(equal + 1));
        const auto wrong = [&] { return "linha " + std::to_string(number) + ": não entendi \"" + line + "\""; };
        char rest = 0;
        if (equal == std::string::npos) return wrong();
        if (name == "jogo") out.disc = value;
        else if (name == "psp") out.extras = value;
        else if (name == "xbox") out.movies = value;
        else if (name == "texturas") out.packs = value;
        else if (name == "controles") out.controls = value;
        else if (name == "saves") out.saves = value;
        else if (name == "posicao" || name == "posição") {
            out.placed = !value.empty();
            if (out.placed && std::sscanf(value.c_str(), "%d,%d%c", &out.left, &out.top, &rest) != 2) return wrong();
        } else if (value.empty()) return wrong();
        else if (name == "tela_cheia" || name == "vsync" || name == "rastro" || name == "calor" || name == "iluminacao" || name == "iluminação") {
            bool& to = name == "vsync" ? out.vsync : name == "rastro" ? out.trail : name == "calor" ? out.heat : name.starts_with("ilumina") ? out.lighting : out.fullScreen;
            if (value == "sim") to = true;
            else if (value == "nao" || value == "não") to = false;
            else return wrong();
        } else if (name == "janela") {
            constexpr const char* kMaximized = " maximizada";
            out.maximized = value.ends_with(kMaximized);
            const std::string size = out.maximized ? value.substr(0, value.size() - std::strlen(kMaximized)) : value;
            if (std::sscanf(size.c_str(), "%dx%d%c", &out.width, &out.height, &rest) != 2 || out.width < 320 || out.height < 240 || out.width > 16384 || out.height > 16384) return wrong();
        } else if (name == "escala") {
            if (value == "auto") out.scale = 0;
            else if (value == "1" || value == "2" || value == "4" || value == "8") out.scale = value[0] - '0';
            else return wrong();
        } else if (name == "quadros") {
            const auto known = std::find_if(std::begin(kRates), std::end(kRates), [&](int rate) { return rateText(rate) == value; });
            if (known == std::end(kRates)) return wrong();
            out.rate = *known;
        } else if (name == "falas") {
            if (std::sscanf(value.c_str(), "%d%c", &out.voice, &rest) != 1 || out.voice < 0 || out.voice > 100) return wrong();
        } else if (name == "proporcao" || name == "proporção") {
            double across = 0, down = 0;
            if (value == "auto") out.widest = 0;
            else if (std::sscanf(value.c_str(), "%lf:%lf%c", &across, &down, &rest) == 2 && across > 0 && down > 0) out.widest = across / down;
            else return wrong();
        } else if (name == "botoes" || name == "botões") {
            if (!parseButtons(value, out.buttons)) return wrong();
        } else if (name == "controle_unico") {
            if (value != "jogador1" && value != "jogador2") return wrong();
            out.padSecond = value == "jogador2";
        } else if (name == "idioma") {
            const auto known = std::find_if(g_languages.begin(), g_languages.end(), [&](const Language& one) { return value == one.setting; });
            if (known == g_languages.end()) return wrong();
            out.language = static_cast<int>(known - g_languages.begin());
        } else if (name == "nitidez") {
            std::string point = value;
            if (const size_t comma = point.find(','); comma != std::string::npos) point[comma] = '.';
            float amount = 0;
            if (std::sscanf(point.c_str(), "%f%c", &amount, &rest) != 1 || !(amount >= 0 && amount <= 1)) return wrong();
            out.sharpness = amount;
        } else return wrong();
    }
    return {};
}

}  // namespace jlh::app
