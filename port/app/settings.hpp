// O arquivo de configuração do jogo aberto com dois cliques: "nome = valor", um por linha, e # para comentários.
#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "../platform/say.hpp"
#include "buttons.hpp"

namespace jlh::app {

// Os idiomas dos textos: em settings.txt, na tela (em Latin-1, como as fontes do jogo) e a coluna das tabelas do jogo, nos que o disco traz. Os outros vêm de um
// arquivo cada, e entram na lista em addLanguages (translation.hpp).
struct Language {
    std::string setting, label, column;
    std::filesystem::path file{};
};
inline std::vector<Language> g_languages = {{"english", "English", "english"}, {"spanish", "Espa\xF1ol", "spanish"}, {"german", "Deutsch", "german"},
                                            {"french", "Fran\xE7" "ais", "french"}, {"italian", "Italiano", "italian"}};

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
    "# Settings of Portable Justice. Delete this file to go back to the usual ones.\n"
    "\n"
    "# Start in full screen (a window without borders, as large as the screen): yes or no. In the game, Alt+Enter or F11 switches.\n"
    "fullscreen = yes\n"
    "\n"
    "# Size of the window, when not in full screen, and \"maximized\" after it if it was. The game keeps the last one here.\n"
    "window = 1280x720\n"
    "\n"
    "# Place of the window, such as 100,50. The game keeps the last one here. Empty: Windows chooses.\n"
    "position =\n"
    "\n"
    "# Resolution of the picture, in times the PS2's: auto, 1, 2, 4 or 8.\n"
    "scale = auto\n"
    "\n"
    "# Shape of the picture while playing: auto (the screen's), 4:3, 16:9, 16:10, 21:9 or 32:9.\n"
    "aspect = auto\n"
    "\n"
    "# Sharpness, from 0 to 1.\n"
    "sharpness = 0.3\n"
    "\n"
    "# Frames per second: auto (the screen's), 60, 120, 144, 240 or unlimited. The game always runs at 60 steps; the rest are pictures between them.\n"
    "framerate = auto\n"
    "\n"
    "# Wait for the screen to show each picture: yes or no. With yes, no more pictures come out than the screen shows; with no, a picture may look cut.\n"
    "vsync = yes\n"
    "\n"
    "# Trail of the last picture, when the camera moves closer or away: yes or no.\n"
    "motion_trail = yes\n"
    "\n"
    "# Hot air that shakes what is behind it: yes or no.\n"
    "heat_haze = yes\n"
    "\n"
    "# Extra lighting, which the original game does not have: explosions and glows light up what is near them. yes or no.\n"
    "lighting = no\n"
    "\n"
    "# Volume of the voices while playing, from 0 to 100, on top of the effects volume, which is in the game itself.\n"
    "voice_volume = 100\n"
    "\n"
    "# Buttons shown in the texts: auto (what you used last), keyboard, xbox, playstation or ps2.\n"
    "button_icons = auto\n"
    "\n"
    "# Whose controller it is when there is only one: player1 (along with the keyboard) or player2 (player 1 keeps the keyboard).\n"
    "# With two controllers, the first is player 1's and the second is player 2's, who joins with Start.\n"
    "one_controller = player1\n"
    "\n"
    "# Language of the game's texts: english, portuguese, spanish, german, french or italian. The voices are always in English. With the last four, which are\n"
    "# the ones in the disc, what it does not translate stays in English too. The name of another file of the languages folder, without .txt, also works.\n"
    "language = english\n"
    "\n"
    "# Your disc image (.iso), of the PlayStation 2 (USA) or of the Xbox, or the folder with its files. Empty: look near the program.\n"
    "game =\n"
    "\n"
    "# Optional: your disc image (.iso) of the PSP version, or the folder with its files (the one that has PSP_GAME inside), for what only it has.\n"
    "psp =\n"
    "\n"
    "# Optional: your disc image (.iso) of the Xbox version, or the folder with its files (the one that has res inside), for its movies, which look better.\n"
    "xbox =\n"
    "\n"
    "# Texture packs, from the textures folder next to this file: the top one comes first, with | between them and * before the ones that are off.\n"
    "texture_packs =\n"
    "\n"
    "# File of the keyboard and controller. Empty: controls.cfg next to the program, or the usual one.\n"
    "controls =\n"
    "\n"
    "# Folder of the saves. Empty: saves, next to this file.\n"
    "saves =\n";

// Os nomes de antes, quando o arquivo era o configuracao.txt: continuam valendo. valueNow recebe o nome já trocado.
inline std::string nameNow(const std::string& name) {
    static constexpr const char* kOld[][2] = {
        {"tela_cheia", "fullscreen"}, {"janela", "window"}, {"posicao", "position"}, {"posição", "position"}, {"escala", "scale"}, {"proporcao", "aspect"}, {"proporção", "aspect"},
        {"nitidez", "sharpness"}, {"quadros", "framerate"}, {"rastro", "motion_trail"}, {"calor", "heat_haze"}, {"iluminacao", "lighting"}, {"iluminação", "lighting"},
        {"falas", "voice_volume"}, {"botoes", "button_icons"}, {"botões", "button_icons"}, {"controle_unico", "one_controller"}, {"idioma", "language"}, {"jogo", "game"},
        {"texturas", "texture_packs"}, {"controles", "controls"}};
    for (const auto& [old, now] : kOld)
        if (name == old) return now;
    return name;
}
inline std::string valueNow(const std::string& name, const std::string& value) {
    static constexpr const char* kOld[][3] = {
        {"", "sim", "yes"}, {"", "nao", "no"}, {"", "não", "no"}, {"framerate", "livre", "unlimited"}, {"button_icons", "teclado", "keyboard"},
        {"one_controller", "jogador1", "player1"}, {"one_controller", "jogador2", "player2"}, {"language", "ingles", "english"}, {"language", "portugues", "portuguese"},
        {"language", "espanhol", "spanish"}, {"language", "alemao", "german"}, {"language", "frances", "french"}, {"language", "italiano", "italian"}};
    constexpr const char* kMaximized = " maximizada";
    if (name == "window" && value.ends_with(kMaximized)) return value.substr(0, value.size() - std::strlen(kMaximized)) + " maximized";
    const bool yesOrNo = name == "fullscreen" || name == "vsync" || name == "motion_trail" || name == "heat_haze" || name == "lighting";
    for (const auto& [where, old, now] : kOld)
        if (value == old && (*where ? name == where : yesOrNo)) return now;
    return value;
}

inline bool parseButtons(const std::string& value, ButtonStyle& out) {
    if (value == "auto") out = ButtonStyle::automatic;
    else if (value == "keyboard") out = ButtonStyle::keys;
    else if (value == "xbox") out = ButtonStyle::xbox;
    else if (value == "playstation") out = ButtonStyle::playstation;
    else if (value == "ps2") out = ButtonStyle::ps2;
    else return false;
    return true;
}

constexpr int kRates[] = {0, 60, 120, 144, 240, Settings::kNoLimit};
inline std::string rateText(int rate) { return !rate ? "auto" : rate < 0 ? "unlimited" : std::to_string(rate); }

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
        const std::string name = nameNow(trim(line.substr(0, equal))), value = equal == std::string::npos ? "" : valueNow(name, trim(line.substr(equal + 1)));
        const auto wrong = [&] { return say("line ", "linha ") + std::to_string(number) + say(": this is not clear: \"", ": não entendi \"") + line + "\""; };
        char rest = 0;
        if (equal == std::string::npos) return wrong();
        if (name == "game") out.disc = value;
        else if (name == "psp") out.extras = value;
        else if (name == "xbox") out.movies = value;
        else if (name == "texture_packs") out.packs = value;
        else if (name == "controls") out.controls = value;
        else if (name == "saves") out.saves = value;
        else if (name == "position") {
            out.placed = !value.empty();
            if (out.placed && std::sscanf(value.c_str(), "%d,%d%c", &out.left, &out.top, &rest) != 2) return wrong();
        } else if (value.empty()) return wrong();
        else if (name == "fullscreen" || name == "vsync" || name == "motion_trail" || name == "heat_haze" || name == "lighting") {
            bool& to = name == "vsync" ? out.vsync : name == "motion_trail" ? out.trail : name == "heat_haze" ? out.heat : name == "lighting" ? out.lighting : out.fullScreen;
            if (value == "yes") to = true;
            else if (value == "no") to = false;
            else return wrong();
        } else if (name == "window") {
            constexpr const char* kMaximized = " maximized";
            out.maximized = value.ends_with(kMaximized);
            const std::string size = out.maximized ? value.substr(0, value.size() - std::strlen(kMaximized)) : value;
            if (std::sscanf(size.c_str(), "%dx%d%c", &out.width, &out.height, &rest) != 2 || out.width < 320 || out.height < 240 || out.width > 16384 || out.height > 16384) return wrong();
        } else if (name == "scale") {
            if (value == "auto") out.scale = 0;
            else if (value == "1" || value == "2" || value == "4" || value == "8") out.scale = value[0] - '0';
            else return wrong();
        } else if (name == "framerate") {
            const auto known = std::find_if(std::begin(kRates), std::end(kRates), [&](int rate) { return rateText(rate) == value; });
            if (known == std::end(kRates)) return wrong();
            out.rate = *known;
        } else if (name == "voice_volume") {
            if (std::sscanf(value.c_str(), "%d%c", &out.voice, &rest) != 1 || out.voice < 0 || out.voice > 100) return wrong();
        } else if (name == "aspect") {
            double across = 0, down = 0;
            if (value == "auto") out.widest = 0;
            else if (std::sscanf(value.c_str(), "%lf:%lf%c", &across, &down, &rest) == 2 && across > 0 && down > 0) out.widest = across / down;
            else return wrong();
        } else if (name == "button_icons") {
            if (!parseButtons(value, out.buttons)) return wrong();
        } else if (name == "one_controller") {
            if (value != "player1" && value != "player2") return wrong();
            out.padSecond = value == "player2";
        } else if (name == "language") {
            const auto known = std::find_if(g_languages.begin(), g_languages.end(), [&](const Language& one) { return value == one.setting; });
            if (known == g_languages.end()) return wrong();
            out.language = static_cast<int>(known - g_languages.begin());
        } else if (name == "sharpness") {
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
